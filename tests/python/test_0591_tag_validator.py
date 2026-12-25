import re
import unittest

from helpers import load_solution, rng

module = load_solution("0591-tag-validator.py")
solve = module.Solution().isValid


def brute(code):
    """Collapse CDATA sections, then innermost elements, until only the root is left."""
    code = re.sub(r"<!\[CDATA\[.*?\]\]>", "#", code)
    while True:
        reduced = re.sub(r"<([A-Z]{1,9})>[^<]*</\1>", "@", code)
        if reduced == code:
            return code == "@"
        code = reduced


def snippet(random, depth):
    name = random.choice(("A", "B", "ABCDEFGHI"))
    inside = "".join(random.choice(("x", " ", ">", "]]>", "<![CDATA[<A>]]>", "<![CDATA[]]]]>"))
                     if depth == 0 or random.random() < 0.6 else snippet(random, depth - 1)
                     for _ in range(random.randint(0, 3)))
    return f"<{name}>{inside}</{name}>"


class TagValidatorTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('<DIV>This is the first line <![CDATA[<div>]]></DIV>'), True)
        self.assertEqual(solve('<DIV>>>  ![cdata[]] <![CDATA[<div>]>]]>]]>>]</DIV>'), True)
        self.assertEqual(solve('<A>  <B> </A>   </B>'), False)

    def test_random(self):
        random = rng()
        outcomes = set()
        for _ in range(6000):
            code = snippet(random, 2)
            for _ in range(random.randint(0, 2)):
                at = random.randrange(len(code))
                insert = random.choice(("", "", "<", ">", "/", "A", "a", "</A>", "<B>", "!", "]"))
                code = code[:at] + insert + code[at + 1:]
            if code:
                self.assertEqual(solve(code), brute(code), code)
                outcomes.add(solve(code))
        self.assertEqual(outcomes, {True, False})

    def test_names(self):
        self.assertFalse(solve("<ABCDEFGHIJ></ABCDEFGHIJ>"))
        self.assertFalse(solve("<></>"))
        self.assertFalse(solve("<a></a>"))
        self.assertFalse(solve("<A></A><B></B>"))
        self.assertTrue(solve("<A>" * 71 + "</A>" * 71))


if __name__ == "__main__":
    unittest.main()
