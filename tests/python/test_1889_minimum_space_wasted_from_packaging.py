import unittest

from helpers import load_solution, rng, timed

module = load_solution("1889-minimum-space-wasted-from-packaging.py")
solve = module.Solution().minWastedSpace


def brute(packages, boxes):
    totals = []
    for sizes in boxes:
        if max(sizes) >= max(packages):
            totals.append(sum(min(s for s in sizes if s >= p) - p for p in packages))
    return min(totals) % (10**9 + 7) if totals else -1


class MinimumSpaceWastedFromPackagingTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3, 5], [[4, 8], [2, 8]]), 6)
        self.assertEqual(solve([2, 3, 5], [[1, 4], [2, 3], [3, 4]]), -1)
        self.assertEqual(solve([3, 5, 8, 10, 11, 12], [[12], [11, 9], [10, 5, 14]]), 9)

    def test_random(self):
        random = rng()
        for _ in range(3000):
            packages = [random.randint(1, 15) for _ in range(random.randint(1, 8))]
            boxes = [random.sample(range(1, 18), random.randint(1, 5)) for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(packages, boxes), brute(packages, boxes), (packages, boxes))

    def test_large(self):
        n = 100000
        # The exact totals exceed the modulus, so comparing reduced values would be wrong.
        result, seconds = timed(solve, [1] * n, [[size] for size in range(n, 0, -1)])
        self.assertEqual(result, 0)
        self.assertLess(seconds, 2)
        self.assertEqual(solve([1] * n, [[n], [n - 1]]), (n - 2) * n % (10**9 + 7))
        self.assertEqual(solve(list(range(1, n + 1)), [list(range(1, n + 1))]), 0)


if __name__ == "__main__":
    unittest.main()
