import unittest
from functools import cache
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1691-maximum-height-by-stacking-cuboids.py")
solve = module.Solution().maxHeight


def brute(cuboids):
    @cache
    def stack(used, base):
        best = 0
        for i, box in enumerate(cuboids):
            if not used >> i & 1:
                for turned in set(permutations(box)):
                    if all(x <= y for x, y in zip(turned, base)):
                        best = max(best, turned[2] + stack(used | 1 << i, turned))
        return best

    return stack(0, (100, 100, 100))


class MaximumHeightByStackingCuboidsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[50, 45, 20], [95, 37, 53], [45, 23, 12]]), 190)
        self.assertEqual(solve([[38, 25, 45], [76, 35, 3]]), 76)
        self.assertEqual(
            solve([[7, 11, 17], [7, 17, 11], [11, 7, 17], [11, 17, 7], [17, 7, 11], [17, 11, 7]]),
            102,
        )

    def test_random(self):
        random = rng()
        for _ in range(300):
            cuboids = [[random.randint(1, 6) for _ in range(3)] for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(cuboids), brute(cuboids), cuboids)

    def test_large(self):
        result, seconds = timed(solve, [[100, 100, 100]] * 100)
        self.assertEqual(result, 10**4)
        self.assertLess(seconds, 0.5)


if __name__ == "__main__":
    unittest.main()
