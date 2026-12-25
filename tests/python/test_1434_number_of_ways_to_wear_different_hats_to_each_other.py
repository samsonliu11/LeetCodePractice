import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("1434-number-of-ways-to-wear-different-hats-to-each-other.py")
solve = module.Solution().numberWays


def brute(hats):
    return sum(len(set(worn)) == len(worn) for worn in product(*hats))


class NumberOfWaysToWearDifferentHatsToEachOtherTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[3, 4], [4, 5], [5]]), 1)
        self.assertEqual(solve([[3, 5, 1], [3, 5]]), 4)
        self.assertEqual(solve([[1, 2, 3, 4], [1, 2, 3, 4], [1, 2, 3, 4], [1, 2, 3, 4]]), 24)

    def test_random(self):
        random = rng()
        for _ in range(400):
            hats = [random.sample(range(35, 41), random.randint(1, 5))
                    for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(hats), brute(hats))

    def test_large(self):
        result, seconds = timed(solve, [list(range(1, 41))] * 10)
        expected = 1
        for i in range(10):
            expected = expected * (40 - i) % (10**9 + 7)
        self.assertEqual(result, expected)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
