import unittest
from itertools import combinations

from helpers import load_solution, rng

module = load_solution("0757-set-intersection-size-at-least-two.py")
solve = module.Solution().intersectionSizeTwo


def brute(intervals):
    points = range(max(end for _, end in intervals) + 1)
    return next(size for size in range(2, len(points) + 1) for chosen in combinations(points, size)
                if all(sum(a <= p <= b for p in chosen) >= 2 for a, b in intervals))


class SetIntersectionSizeAtLeastTwoTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 3], [3, 7], [8, 9]]), 5)
        self.assertEqual(solve([[1, 3], [1, 4], [2, 5], [3, 5]]), 3)
        self.assertEqual(solve([[1, 2], [2, 3], [2, 4], [4, 5]]), 5)

    def test_random(self):
        random = rng()
        for _ in range(800):
            intervals = [sorted(random.sample(range(9), 2)) for _ in range(random.randint(1, 6))]
            self.assertEqual(solve(intervals), brute(intervals), intervals)

    def test_large(self):
        spans = [[3 * i, 3 * i + 1] for i in range(3000)]
        self.assertEqual(solve(spans), 6000)
        self.assertEqual(solve([[i, 10**8 - i] for i in range(3000)]), 2)


if __name__ == "__main__":
    unittest.main()
