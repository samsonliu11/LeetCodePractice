import unittest

from helpers import load_solution, rng

module = load_solution("2354-number-of-excellent-pairs.py")
solve = module.Solution().countExcellentPairs


class NumberOfExcellentPairsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 1], 3), 5)
        self.assertEqual(solve([5, 1, 1], 10), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            nums = [random.randint(1, 40) for _ in range(random.randint(1, 12))]
            k = random.randint(1, 12)
            distinct = set(nums)
            expected = sum(bin(a | b).count("1") + bin(a & b).count("1") >= k for a in distinct for b in distinct)
            self.assertEqual(solve(nums, k), expected)


if __name__ == "__main__":
    unittest.main()
