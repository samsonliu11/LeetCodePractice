import unittest

from helpers import load_solution, rng

module = load_solution("0354-russian-doll-envelopes.py")
solve = module.Solution().maxEnvelopes


class RussianDollEnvelopesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[5, 4], [6, 4], [6, 7], [2, 3]]), 3)
        self.assertEqual(solve([[1, 1], [1, 1], [1, 1]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            boxes = [[random.randint(1, 7), random.randint(1, 7)] for _ in range(random.randint(1, 12))]
            depth = {}
            for w, h in sorted(boxes):
                depth[w, h] = 1 + max((d for (a, b), d in depth.items() if a < w and b < h), default=0)
            self.assertEqual(solve(boxes), max(depth.values()))


if __name__ == "__main__":
    unittest.main()
