"""Regression checks for the cub3D scene parser."""

import os
import pathlib
import subprocess
import sys
import tempfile
import unittest


CHECKER = pathlib.Path(sys.argv.pop(1)).resolve()


class ParserTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = pathlib.Path(self.directory.name)
        # Existence/readability only: XPM decoding belongs to a later stage.
        (self.root / "wall.xpm").write_text("texture placeholder\n")
        self.headers = [
            "NO wall.xpm", "SO wall.xpm", "WE wall.xpm", "EA wall.xpm",
            "F 0,128,255", "C 255,0,42",
        ]
        self.rows = [" 11111", " 1N001", " 11111"]

    def scene(self, headers=None, rows=None):
        if headers is None:
            headers = self.headers
        if rows is None:
            rows = self.rows
        return "\n".join(headers + [""] + rows) + "\n"

    def run_scene(self, content, success=True, name="scene.cub"):
        if isinstance(content, str):
            content = content.encode()
        path = self.root / name
        path.write_bytes(content)
        result = subprocess.run(
            [str(CHECKER), str(path)], cwd=self.root, capture_output=True,
            text=True, timeout=10,
        )
        self.assertEqual(result.returncode, 0 if success else 1, result.stderr)
        if success:
            self.assertIn("Scene validated.", result.stdout)
            self.assertEqual(result.stderr, "")
        else:
            self.assertTrue(result.stderr.startswith("Error\n"), result.stderr)
            self.assertGreater(len(result.stderr.splitlines()), 1)
            self.assertEqual(result.stdout, "")
        return result

    def test_values_and_raw_map(self):
        result = self.run_scene(self.scene())
        self.assertIn("F=0080FF\nC=FF002A\n", result.stdout)
        self.assertIn("RAW_MAP=6x3\n[ 11111]\n[ 1N001]\n", result.stdout)
        self.assertIn("PLAYER=N 2.5 1.5", result.stdout)
        self.assertIn("NO=wall.xpm\nSO=wall.xpm\n", result.stdout)

    def test_header_order_whitespace_and_black(self):
        headers = ["\tC 0, 0, 0\t", "", "WE\twall.xpm\t", "SO wall.xpm",
                   "F 255 , 255 , 255", "EA wall.xpm", "NO wall.xpm"]
        result = self.run_scene(self.scene(headers))
        self.assertIn("F=FFFFFF\nC=000000\n", result.stdout)

    def test_line_endings(self):
        for text in (self.scene().rstrip("\n"), self.scene().replace("\n", "\r\n")):
            with self.subTest(text=text[-20:]):
                self.run_scene(text)

    def test_every_missing_field(self):
        for i in range(6):
            with self.subTest(identifier=self.headers[i]):
                self.run_scene(self.scene(self.headers[:i] + self.headers[i + 1:]), False)

    def test_every_duplicate_field(self):
        for header in self.headers:
            with self.subTest(header=header):
                self.run_scene(self.scene(self.headers + [header]), False)

    def test_malformed_rgb(self):
        values = ["", "1,2", "1,2,3,4", "1,,3", ",1,2", "1,2,",
                  "256,0,0", "0,-1,0", "+1,0,0", "1.0,2,3", "a,2,3",
                  "99999999999999999999,0,0", "0,0,256", "1 2 3",
                  "1,2,3 garbage", "1,2,3,", "1,2 3", "1,2,3#comment"]
        for identifier in ("F", "C"):
            for value in values:
                with self.subTest(identifier=identifier, value=value):
                    headers = self.headers.copy()
                    headers[4 if identifier == "F" else 5] = identifier + " " + value
                    self.run_scene(self.scene(headers), False)

    def test_bad_texture(self):
        (self.root / "empty.xpm").touch()
        (self.root / "directory.xpm").mkdir()
        for value in ("", "missing.xpm", "empty.xpm", "directory.xpm"):
            with self.subTest(value=value):
                headers = self.headers.copy()
                headers[0] = "NO " + value
                self.run_scene(self.scene(headers), False)

    def test_empty_and_incomplete_files(self):
        for content in ("", " \t\n\n", "NO wall.xpm\n", self.scene(rows=[])):
            with self.subTest(content=content):
                self.run_scene(content, False)

    def test_header_typos(self):
        for header in ("XX wall.xpm", "NOwall.xpm", "N wall.xpm", "NO", "F"):
            with self.subTest(header=header):
                self.run_scene(self.scene([header] + self.headers[1:]), False)

    def test_map_order_and_separators(self):
        self.run_scene(self.scene(rows=self.rows + ["", ""]))
        for rows in (["111", "", "1N1", "111"], self.rows + ["NO wall.xpm"],
                     self.rows + ["", "111"]):
            with self.subTest(rows=rows):
                self.run_scene(self.scene(rows=rows), False)
        self.run_scene(self.scene(["111", "1N1", "111"] + self.headers), False)

    def test_file_errors(self):
        self.run_scene(self.scene(), False, "scene.txt")
        self.run_scene(self.scene(), False, "scene.cub.bak")
        missing = subprocess.run([str(CHECKER), "missing.cub"], cwd=self.root,
                                 capture_output=True, text=True, timeout=10)
        self.assertEqual(missing.returncode, 1)
        self.assertTrue(missing.stderr.startswith("Error\n"))
        directory = self.root / "directory.cub"
        directory.mkdir()
        result = subprocess.run([str(CHECKER), str(directory)], cwd=self.root,
                                capture_output=True, text=True, timeout=10)
        self.assertEqual(result.returncode, 1)
        self.assertIn("Cannot read scene file", result.stderr)

    def test_argument_count(self):
        for args in ([], ["one.cub", "two.cub"]):
            with self.subTest(args=args):
                result = subprocess.run([str(CHECKER)] + args, capture_output=True,
                                        text=True, timeout=10)
                self.assertEqual(result.returncode, 1)
                self.assertIn("Error\nUsage:", result.stderr)

    def test_nul_byte(self):
        content = self.scene().encode()
        for position in (0, len(content) // 2, len(content)):
            with self.subTest(position=position):
                self.run_scene(content[:position] + b"\x00" + content[position:], False)

    def test_multiple_read_chunks(self):
        rows = ["1" * 5000, "1N" + "0" * 4997 + "1", "1" * 5000]
        result = self.run_scene(self.scene(rows=rows))
        self.assertIn("RAW_MAP=5000x3", result.stdout)

    def test_ragged_rows_and_trailing_spaces_preserved(self):
        result = self.run_scene(self.scene(rows=[" 1111  ", " 1N1", " 111"]))
        self.assertIn("RAW_MAP=7x3\n[ 1111  ]\n[ 1N1]\n[ 111]\n", result.stdout)

    def test_invalid_cells_and_player_counts(self):
        for rows in (["111", "1X1", "111"], ["111", "1\t1", "111"],
                     ["111", "1N1", "1S1", "111"], ["111", "101", "111"]):
            with self.subTest(rows=rows):
                self.run_scene(self.scene(rows=rows), False)

    def test_open_maps(self):
        for rows in (
            ["0N0"],
            ["1", "N", "1"],
            ["1N1", "111"],
            ["111", "N01", "111"],
            ["111", "10N", "111"],
            ["111", "1N1"],
            ["1111", "1N01", "11"],
            ["11", "1N01", "1111"],
            ["11111", "1N 01", "11111"],
            ["111", "1N1", "   ", "111"],
            ["111 111", "1N1 100", "111 111"],
        ):
            with self.subTest(rows=rows):
                self.run_scene(self.scene(rows=rows), False)

    def test_void_rows_and_disconnected_closed_rooms(self):
        rows = ["111  111", "1N1  101", "111  111", "     ", "11"]
        result = self.run_scene(self.scene(rows=rows))
        self.assertIn("RAW_MAP=8x5", result.stdout)
        self.assertIn("[     ]", result.stdout)

    def test_each_orientation(self):
        for direction in "NSEW":
            with self.subTest(direction=direction):
                rows = [" 11111", " 10" + direction + "01", " 11111"]
                result = self.run_scene(self.scene(rows=rows))
                self.assertIn(f"PLAYER={direction} 3.5 1.5", result.stdout)

    def test_named_pipes_do_not_block(self):
        scene = self.root / "pipe.cub"
        texture = self.root / "pipe.xpm"
        os.mkfifo(scene)
        os.mkfifo(texture)
        result = subprocess.run(
            [str(CHECKER), str(scene)], cwd=self.root, capture_output=True,
            text=True, timeout=3,
        )
        self.assertEqual(result.returncode, 1, result.stderr)
        self.run_scene(self.scene(["NO pipe.xpm"] + self.headers[1:]), False)


if __name__ == "__main__":
    unittest.main(verbosity=2)
