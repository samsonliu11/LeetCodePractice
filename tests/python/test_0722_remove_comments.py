import re
import unittest

from helpers import load_solution, rng

module = load_solution("0722-remove-comments.py")
solve = module.Solution().removeComments


def reference(source):
    # Block comments vanish with their newlines; line comments keep theirs.
    text = re.sub(r"//[^\n]*|/\*.*?\*/", "", "\n".join(source), flags=re.S)
    return [line for line in text.split("\n") if line]


class RemoveCommentsTest(unittest.TestCase):
    def test_examples(self):
        source = ["/*Test program */", "int main()", "{ ", "  // variable declaration ", "int a, b, c;",
                  "/* This is a test", "   multiline  ", "   comment for ", "   testing */", "a = b + c;", "}"]
        self.assertEqual(solve(source), ["int main()", "{ ", "  ", "int a, b, c;", "a = b + c;", "}"])
        self.assertEqual(solve(["a/*comment", "line", "more_comment*/b"]), ["ab"])

    def test_marker_overlaps(self):
        self.assertEqual(solve(["a/*/b*/c"]), ["ac"])
        self.assertEqual(solve(["a//*b", "c"]), ["a", "c"])
        self.assertEqual(solve(["/*//*/x"]), ["x"])
        self.assertEqual(solve(["a/**/b", "", "*/"]), ["ab", "*/"])

    def test_random(self):
        random = rng()
        checked = 0
        while checked < 3000:
            source = ["".join(random.choices("/*ab", k=random.randint(0, 8))) for _ in range(random.randint(1, 5))]
            # Skip inputs whose last block comment never closes.
            stripped = re.sub(r"//[^\n]*|/\*.*?\*/", " ", "\n".join(source), flags=re.S)
            if "/*" in stripped:
                continue
            checked += 1
            self.assertEqual(solve(source), reference(source))


if __name__ == "__main__":
    unittest.main()
