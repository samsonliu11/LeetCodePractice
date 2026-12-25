import unittest

from helpers import load_solution, rng, timed

module = load_solution("1388-pizza-with-3n-slices.py")
solve = module.Solution().maxSizeSlices


def brute(slices):
    if not slices:
        return 0
    size, best = len(slices), 0
    for i in range(size):
        gone = {i, (i - 1) % size, (i + 1) % size}
        # Keep the circular order starting right behind the removed trio.
        rest = [slices[(i + 2 + j) % size] for j in range(size - 3)]
        assert len(gone) == 3
        best = max(best, slices[i] + brute(rest))
    return best


class PizzaWith3nSlicesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5, 6]), 10)
        self.assertEqual(solve([8, 9, 8, 6, 1, 1]), 16)

    def test_random(self):
        random = rng()
        for _ in range(200):
            slices = [random.randint(1, 9) for _ in range(3 * random.randint(1, 4))]
            self.assertEqual(solve(slices), brute(slices), slices)

    def test_large(self):
        result, seconds = timed(solve, [1000] * 498)
        self.assertEqual(result, 166000)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
