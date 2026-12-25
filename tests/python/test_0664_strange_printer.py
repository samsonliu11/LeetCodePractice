import unittest

from helpers import load_solution, rng, timed

module = load_solution("0664-strange-printer.py")
solve = module.Solution().strangePrinter


def brute(s):
    """Breadth-first search over canvases, printing any letter over any range."""
    layer, turns, seen = {"." * len(s)}, 0, set()
    while s not in layer:
        seen |= layer
        layer = {now[:i] + c * (j - i) + now[j:] for now in layer for i in range(len(s))
                 for j in range(i + 1, len(s) + 1) for c in set(s)} - seen
        turns += 1
    return turns


class StrangePrinterTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('aaabbb'), 2)
        self.assertEqual(solve('aba'), 2)

    def test_random(self):
        random = rng()
        for _ in range(100):
            s = "".join(random.choices("abc", k=random.randint(1, 6)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        result, seconds = timed(solve, "ab" * 50)
        self.assertEqual(result, 51)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
