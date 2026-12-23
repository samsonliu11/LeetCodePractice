import unittest

from helpers import load_solution, rng

module = load_solution("0394-decode-string.py")
solve = module.Solution().decodeString


def random_encoding(random, depth):
    """Returns an encoded string together with its expansion."""
    encoded, decoded = "", ""
    for _ in range(random.randint(1, 3)):
        if depth and random.random() < 0.5:
            count = random.choice((1, 2, 3, 12))
            inner, expanded = random_encoding(random, depth - 1)
            encoded += f"{count}[{inner}]"
            decoded += expanded * count
        else:
            letters = "".join(random.choices("abc", k=random.randint(1, 3)))
            encoded += letters
            decoded += letters
    return encoded, decoded


class DecodeStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("3[a]2[bc]"), "aaabcbc")
        self.assertEqual(solve("3[a2[c]]"), "accaccacc")
        self.assertEqual(solve("2[abc]3[cd]ef"), "abcabccdcdcdef")
        self.assertEqual(solve("300[z]"), "z" * 300)
        self.assertEqual(solve("1[1[1[1[1[1[1[1[1[a]]]]]]]]]"), "a")

    def test_random(self):
        random = rng()
        for _ in range(2000):
            encoded, decoded = random_encoding(random, 3)
            self.assertEqual(solve(encoded), decoded)


if __name__ == "__main__":
    unittest.main()
