import unittest

from helpers import load_solution, rng, timed

module = load_solution("2122-recover-the-original-array.py")
solve = module.Solution().recoverArray


class RecoverTheOriginalArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 10, 6, 4, 8, 12]), [3, 7, 11])
        self.assertEqual(solve([1, 1, 3, 3]), [2, 2])
        self.assertEqual(solve([5, 435]), [220])

    def test_random(self):
        random = rng()
        for _ in range(600):
            n, k = random.randint(1, 7), random.randint(1, 6)
            source = [random.randint(k + 1, 25) for _ in range(n)]
            nums = [x - k for x in source] + [x + k for x in source]
            random.shuffle(nums)
            found = solve(nums[:])
            self.assertEqual(len(found), n)
            self.assertGreater(min(found), 0)
            self.assertTrue(any(sorted([x - j for x in found] + [x + j for x in found]) == sorted(nums)
                                for j in range(1, 40)))

    def test_large(self):
        _, seconds = timed(solve, [2 * i + 1 for i in range(1000)] + [2 * i + 2001 for i in range(1000)])
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
