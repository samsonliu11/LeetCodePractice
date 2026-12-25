import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("4137-sort-array-using-prefix-reversals-ii.py")
solve = module.Solution().sortArray


class SortArrayUsingPrefixReversalsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([3, 2, 0, 1], [2, 3, 4], [2, 3, 7]), 9)
        self.assertEqual(solve([2, 1, 0], [2, 1], [5, 8]), -1)
        self.assertEqual(solve([0, 1, 3, 2], [2, 3, 4], [1, 1, 9]), 12)

    def test_random(self):
        random = rng()
        for _ in range(40):
            n = random.randint(1, 5)
            pre = random.sample(range(1, n + 1), random.randint(1, n))
            cost = [random.randint(1, 20) for _ in pre]
            # Reversals are their own inverses, so distances from the sorted order serve every start.
            distance = {tuple(range(n)): 0}
            changed = True
            while changed:
                changed = False
                for state in list(distance):
                    for size, price in zip(pre, cost):
                        new = tuple(reversed(state[:size])) + state[size:]
                        if distance[state] + price < distance.get(new, 10**9):
                            distance[new] = distance[state] + price
                            changed = True
            for state in permutations(range(n)):
                self.assertEqual(solve(list(state), pre, cost), distance.get(state, -1))

    def test_large(self):
        _, seconds = timed(solve, [1, 0, 3, 2, 5, 4, 7, 6], [2, 3, 4, 5, 6, 7, 8], [100000, 9, 77, 5, 1234, 3, 50])
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
