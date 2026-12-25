import unittest

from helpers import load_solution, rng, timed

module = load_solution("3267-count-almost-equal-pairs-ii.py")
solve = module.Solution().countPairs


class CountAlmostEqualPairsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1023, 2310, 2130, 213]), 4)
        self.assertEqual(solve([1, 10, 100]), 3)

    def test_random(self):
        random = rng()

        def close(x, y):
            size = max(len(str(x)), len(str(y)))
            a, b = str(x).zfill(size), str(y).zfill(size)
            layer = {a}
            for _ in range(2):
                layer |= {t[:i] + t[j] + t[i + 1:j] + t[i] + t[j + 1:] for t in layer for i in range(size) for j in range(i + 1, size)}
            return b in layer

        for _ in range(200):
            nums = [int("".join(random.choices("0123", k=random.randint(1, 5)))) or 1 for _ in range(8)]
            expected = sum(close(nums[i], nums[j]) for i in range(8) for j in range(i))
            self.assertEqual(solve(nums), expected)

    def test_large(self):
        random = rng()
        nums = [int("".join(random.sample("1234567", 7))) for _ in range(5000)]
        _, seconds = timed(solve, nums)
        self.assertLess(seconds, 8)


if __name__ == "__main__":
    unittest.main()
