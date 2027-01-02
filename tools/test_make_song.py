#!/usr/bin/env python3
"""Tests for tools/make_song.py cue-sheet parsing.

Run from the repo root: python3 -m unittest tools.test_make_song
or directly: python3 tools/test_make_song.py
"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import make_song


def parse_text(text):
    with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as f:
        f.write(text)
        path = f.name
    try:
        return make_song.parse(path)
    finally:
        os.unlink(path)


class ParseTest(unittest.TestCase):
    def test_valid_sheet(self):
        title, tick, cues = parse_text(
            "title TEST\nbpm 174\n0:58.0 DROP\n90 CHORUS\n1:30 END\n"
        )
        self.assertEqual(title, "TEST")
        self.assertAlmostEqual(tick, 4 * 60.0 / 174)
        self.assertEqual([c[0] for c in cues], [58.0, 90.0, 90.0])

    def test_seconds_over_59_refused(self):
        with self.assertRaises(SystemExit) as cm:
            parse_text("1:90 DROP\n")
        self.assertIn("seconds must be under 60", str(cm.exception))

    def test_zero_bpm_refused_cleanly(self):
        with self.assertRaises(SystemExit) as cm:
            parse_text("bpm 0\n0:10 DROP\n")
        self.assertIn("bpm must be above 0", str(cm.exception))

    def test_non_numeric_tick_refused_cleanly(self):
        with self.assertRaises(SystemExit) as cm:
            parse_text("tick fast\n0:10 DROP\n")
        self.assertIn("tick must be a number", str(cm.exception))


if __name__ == "__main__":
    unittest.main()
