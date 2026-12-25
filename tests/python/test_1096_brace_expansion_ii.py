import unittest

from helpers import load_solution, rng, timed

module = load_solution("1096-brace-expansion-ii.py")
solve = module.Solution().braceExpansionII


def generate(random, depth):
    """A random expression together with the set it denotes."""
    text, words = "", {""}
    for _ in range(random.randint(1, 3)):
        if depth and random.random() < 0.5:
            parts = [generate(random, depth - 1) for _ in range(random.randint(2, 3))]
            text += "{" + ",".join(part for part, _ in parts) + "}"
            choices = set().union(*(options for _, options in parts))
        else:
            choices = {random.choice("abc")}
            text += min(choices)
        words = {a + b for a in words for b in choices}
    return text, words


class BraceExpansionIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('{a,b}{c,{d,e}}'), ['ac', 'ad', 'ae', 'bc', 'bd', 'be'])
        self.assertEqual(solve('{{a,z},a{b,c},{ab,z}}'), ['a', 'ab', 'ac', 'z'])

    def test_random(self):
        random = rng()
        for _ in range(3000):
            text, words = generate(random, random.randint(0, 3))
            if len(text) <= 60:
                self.assertEqual(solve(text), sorted(words), text)

    def test_large(self):
        result, seconds = timed(solve, "{a,b}" * 12)
        self.assertEqual(len(result), 4096)
        self.assertLess(seconds, 1)
        self.assertEqual(solve("{a," * 14 + "b" + "}" * 14), ["a", "b"])


if __name__ == "__main__":
    unittest.main()
