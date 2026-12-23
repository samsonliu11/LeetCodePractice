import unittest

from helpers import load_solution, rng, timed

module = load_solution("1649-create-sorted-array-through-instructions.py")
solve = module.Solution().createSortedArray


class CreateSortedArrayThroughInstructionsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 5, 6, 2]), 1)
        self.assertEqual(solve([1, 2, 3, 6, 5, 4]), 3)
        self.assertEqual(solve([1, 3, 3, 3, 2, 4, 2, 1, 2]), 4)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            limit = random.choice((4, 100000))
            values = [random.randint(1, limit) for _ in range(random.randint(1, 15))]
            expected = sum(min(sum(p < v for p in values[:i]), sum(p > v for p in values[:i]))
                           for i, v in enumerate(values))
            self.assertEqual(solve(values), expected)

    def test_large(self):
        n = 100000
        # Alternating ends move inward, so the i-th insertion costs i // 2.
        values = [i // 2 + 1 if i % 2 == 0 else n - i // 2 for i in range(n)]
        result, seconds = timed(solve, values)
        self.assertEqual(result, sum(i // 2 for i in range(n)) % (10**9 + 7))
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
