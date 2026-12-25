import unittest

from helpers import load_solution, rng

module = load_solution("2963-count-the-number-of-good-partitions.py")
solve = module.Solution().numberOfGoodPartitions


class CountTheNumberOfGoodPartitionsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4]), 8)
        self.assertEqual(solve([1, 1, 1, 1]), 1)
        self.assertEqual(solve([1, 2, 1, 3]), 2)

    def test_random(self):
        random = rng()
        for _ in range(400):
            n = random.randint(1, 9)
            nums = [random.randint(1, 8) for _ in range(n)]
            expected = 0
            for cuts in range(1 << (n - 1)):
                parts, current = [], {nums[0]}
                for i in range(1, n):
                    if cuts >> (i - 1) & 1:
                        parts.append(current)
                        current = set()
                    current.add(nums[i])
                parts.append(current)
                expected += sum(map(len, parts)) == len(set(nums))
            self.assertEqual(solve(nums), expected)


if __name__ == "__main__":
    unittest.main()
