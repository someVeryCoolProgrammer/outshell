import os
import pathlib
import shlex
import subprocess
import tempfile
import unittest


ROOT = pathlib.Path(__file__).resolve().parents[1]


class TokenizerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp_dir = tempfile.TemporaryDirectory()
        cls.executable = pathlib.Path(cls.temp_dir.name) / "token_harness"

        compiler = shlex.split(os.environ.get("CC", "gcc"))
        subprocess.run(
            compiler
            + [
                "-Wall",
                "-Wextra",
                "-Wpedantic",
                "-I",
                str(ROOT / "include"),
                str(ROOT / "tests" / "token_harness.c"),
                str(ROOT / "src" / "token.c"),
                "-o",
                str(cls.executable),
            ],
            check=True,
            cwd=ROOT,
        )

    @classmethod
    def tearDownClass(cls):
        cls.temp_dir.cleanup()

    def tokenize(self, command):
        result = subprocess.run(
            [str(self.executable), command],
            check=True,
            capture_output=True,
            text=True,
        )
        lines = result.stdout.splitlines()
        count = int(lines[0])
        return lines[1:], count

    def test_separates_words(self):
        tokens, count = self.tokenize("echo hello world")
        self.assertEqual(tokens, ["echo", "hello", "world"])
        self.assertEqual(count, 3)

    def test_collapses_repeated_spaces(self):
        tokens, count = self.tokenize("echo   hello    world")
        self.assertEqual(tokens, ["echo", "hello", "world"])
        self.assertEqual(count, 3)

    def test_single_token(self):
        tokens, count = self.tokenize("help")
        self.assertEqual(tokens, ["help"])
        self.assertEqual(count, 1)

    def test_empty_input(self):
        tokens, count = self.tokenize("")
        self.assertEqual(tokens, [])
        self.assertEqual(count, 0)

    def test_preserves_tabs_inside_tokens(self):
        tokens, count = self.tokenize("echo hello\tworld")
        self.assertEqual(tokens, ["echo", "hello\tworld"])
        self.assertEqual(count, 2)


if __name__ == "__main__":
    unittest.main()
