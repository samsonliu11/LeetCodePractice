import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

Solution = load_solution("0179-largest-number.py").Solution


def brute(nums):
    best = max(int("".join(map(str, p))) for p in permutations(nums))
    return str(best)


class TestLargestNumber(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(Solution().largestNumber([10, 2]), "210")
        self.assertEqual(Solution().largestNumber([3, 30, 34, 5, 9]), "9534330")

    def test_edge_cases(self):
        self.assertEqual(Solution().largestNumber([0]), "0")
        self.assertEqual(Solution().largestNumber([0, 0, 0]), "0")
        self.assertEqual(Solution().largestNumber([1000000000, 1]), "11000000000")
        self.assertEqual(Solution().largestNumber([121, 12]), "12121")
        self.assertEqual(Solution().largestNumber([824, 8247]), "8248247")

    def test_random_against_brute(self):
        r = rng(179)
        for _ in range(1500):
            nums = [r.choice([r.randint(0, 9), r.randint(0, 120), r.randint(0, 2000)]) for _ in range(r.randint(1, 6))]
            self.assertEqual(Solution().largestNumber(nums), brute(nums), nums)

    def test_max_constraints(self):
        r = rng(1790)
        cases = [[r.randint(0, 10 ** 9) for _ in range(100)] for _ in range(300)]
        out, seconds = timed(lambda: [Solution().largestNumber(c) for c in cases])
        self.assertEqual(len(out[0]), sum(len(str(x)) for x in cases[0]))
        self.assertLess(seconds, 3.0)


if __name__ == "__main__":
    unittest.main()
