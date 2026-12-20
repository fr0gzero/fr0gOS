// SPDX-License-Identifier: GPL-3.0-or-later
// Compile the actual FlashFS source against an in-memory NOR with deferred writes.
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define USE_FLASHFS
#define USE_FROG_ROLLING
#define DMA_DATA_ZERO_INIT
#define STATIC_DMA_DATA_AUTO static
#define STATIC_ASSERT(c,m) _Static_assert(c,#m)
#define FLASH_MAX_PAGE_SIZE 256
#define FLASH_PARTITION_SECTOR_COUNT(p) ((p)->endSector + 1)
#define FLASH_TYPE_NOR 1
#define FLASH_TYPE_NAND 2
#define LED1_OFF ((void)0)
#define LED1_TOGGLE ((void)0)
#define ARMING_FLAG(x) armed
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
typedef unsigned flashSector_t;
typedef struct flashGeometry_s {unsigned sectors,sectorSize,pageSize,flashType;} flashGeometry_t;
typedef struct {unsigned startSector,endSector;} flashPartition_t;
static flashGeometry_t geometry = {256,65536,256,1};
static flashPartition_t partition = {0,255};
#define flashGetGeometry() (&geometry)
#define flashPartitionFindByType(x) (&partition)
#define flashPartitionCount() 1
static uint8_t nor[16777216], out[sizeof nor], input[sizeof nor];
static bool armed, failErase;
static unsigned addr, pending, busy, erased;
static void (*callback)(uintptr_t);
static void tick(void){
    if (pending) { unsigned n=pending; pending=0; callback(n); }
    if (busy) busy--;
}
static bool flashIsReady(void){return !pending && !busy;}
#define flashIsReadyOrFail flashIsReady
static void flashFlush(void){}
static void flashEraseCompletely(void){assert(!armed);memset(nor,255,sizeof nor);}
static void flashEraseSector(unsigned a){
    assert(!armed && flashIsReady() && a%65536==0 && a<=sizeof nor-65536);
    if (!failErase) memset(nor+a,255,65536);
    busy=3;
    erased++;
}
static bool flashFrogStartErase(unsigned a){flashEraseSector(a);return true;}
static int flashReadBytes(unsigned a,uint8_t *b,unsigned n){
    assert(flashIsReady() && a<=sizeof nor && n<=sizeof nor-a);
    memcpy(b,nor+a,n);
    return n;
}
static void flashPageProgramBegin(unsigned a,void (*cb)(uintptr_t)){
    assert(flashIsReady());addr=a;callback=cb;
}
static unsigned flashPageProgramContinue(const uint8_t **b,uint32_t *sz,int count){
    unsigned max=256-addr%256;
    for(int j=0;j<count;j++) for(unsigned i=0;i<sz[j] && pending<max;i++){
        assert(addr<sizeof nor && nor[addr]==255);
        nor[addr++]=b[j][i];pending++;
    }
    return pending;
}
static void flashPageProgramFinish(void){}
#include "io/flashfs.c"
static void boot(void){
    pending=busy=0;armed=false;dataWritten=true;flashfsState=FLASHFS_IDLE;
    flashfsClearBuffer();flashfsInit();
}
static void settle(void){
    for(int i=0;i<500 && !flashfsIsReady();i++){tick();flashfsEraseAsync();}
    assert(flashfsIsReady());
}
static void record(const uint8_t *src,unsigned n){
    armed=true;
    assert(flashfsFrogBegin());
    for(unsigned i=0;i<n && !flashfsIsEOF();i++){
        tick();flashfsWriteByte(src[i]);
    }
    tick();armed=false;flashfsClose();
    flashfsEraseAsync();
}
static unsigned download(void){
    unsigned n=flashfsGetOffset();
    for(unsigned i=0;i<n;){
        unsigned k=MIN(n-i,4093u);
        assert(flashfsReadAbs(i,out+i,k)==(int)k);
        i+=k;
    }
    return n;
}
static void check(unsigned first,unsigned count){
    assert(download()==2048*count);
    for(unsigned i=0;i<count;i++){
        for(unsigned j=0;j<2011;j++)assert(out[i*2048+j]==first+i);
    }
}
int main(int argc,char **argv){
    memset(nor,255,sizeof nor);memcpy(nor,"H Product:",10);boot();
    assert(!fr.enabled && !flashfsFrogBegin());
    flashfsEraseAsync();assert(!erased && !memcmp(nor,"H Product:",10));
    flashfsEraseCompletely();flashfsEraseAsync();
    assert(fr.enabled);
    for(unsigned i=1;i<=16;i++){
        memset(input,i,2011);record(input,2011);
        if(i>=4){
            armed=true;
            unsigned before=erased;
            for(int k=0;k<10;k++){tick();flashfsEraseAsync();}
            assert(erased==before && !flashfsFrogBegin());
            armed=false;
            if(i==6 || i==11)boot(); // lost power while erasing
        }
        settle();check(i-MIN(i,3u)+1,MIN(i,3u));
        boot();settle();check(i-MIN(i,3u)+1,MIN(i,3u));
    }
    memset(input,17,FR_SLOT+512);record(input,FR_SLOT+512);settle();boot();settle();
    assert(download()==FR_SLOT+4096);
    assert(!memcmp(out+4096,input,FR_SLOT-sizeof(frogMarker_t)));
    assert(out[0]==15 && out[2048]==16);
    // Sudden loss while recording, without close.
    assert(flashfsFrogBegin());armed=true;
    for(int i=0;i<1900;i++){tick();flashfsWriteByte(18);}
    boot();settle();assert(download()==FR_SLOT+4096 && out[FR_SLOT+2048]==18);
    // Torn header: refuse to reclaim anything.
    nor[FR_SLOT]=0;boot();assert(!fr.enabled && !flashfsFrogBegin());
    memset(nor,255,sizeof nor);geometry.sectors=128;partition.endSector=127;
    boot();assert(!fr.enabled);geometry.sectors=256;partition.endSector=255;boot();
    for(int i=0;i<3;i++){record(input,8091);settle();}
    failErase=true;record(input,8091);
    for(int i=0;i<400;i++){tick();flashfsEraseAsync();}
    assert(fr.failed && !flashfsFrogBegin());failErase=false;
    puts("PASS rotation, power cuts, partial pages, bounds, legacy, geometry, erase failure and armed pause");
    if(argc==3){
        FILE *f=fopen(argv[1],"rb");assert(f);
        unsigned n=fread(input,1,sizeof input,f);fclose(f);
        assert(n>0);
        memset(nor,255,sizeof nor);boot();
        unsigned pos[256],c=0;
        for(unsigned i=0;i+10<n;i+=2048)if(!memcmp(input+i,"H Product:",10)){
            assert(c<255);pos[c++]=i;
        }
        assert(c>=4);pos[c]=n;
        for(unsigned i=0;i<c;i++){
            unsigned size=pos[i+1]-pos[i];
            assert(size<=FR_SLOT-sizeof(frogMarker_t));
            record(input+pos[i],size);settle();boot();settle();
            unsigned start=pos[i<3?0:i-2],len=pos[i+1]-start;
            assert(download()>=len && !memcmp(input+start,out,len));
            printf("PASS flight %u, %u bytes\n",i+1,size);
        }
        f=fopen(argv[2],"wb");assert(f);assert(fwrite(out,1,download(),f)==flashfsGetOffset());fclose(f);
    }
}
