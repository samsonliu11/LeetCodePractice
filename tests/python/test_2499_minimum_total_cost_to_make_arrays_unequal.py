import unittest
from heapq import heappop, heappush

from helpers import load_solution, rng

module = load_solution("2499-minimum-total-cost-to-make-arrays-unequal.py")
solve = module.Solution().minimumTotalCost


class MinimumTotalCostToMakeArraysUnequalTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5], [1, 2, 3, 4, 5]), 10)
        self.assertEqual(solve([2, 2, 2, 1, 3], [1, 2, 2, 3, 3]), 10)
        self.assertEqual(solve([1, 2, 2], [1, 2, 2]), -1)

    def test_random(self):
        random = rng()
        for _ in range(250):
            n = random.randint(1, 5)
            a, b = ([random.randint(1, min(n, 3)) for _ in range(n)] for _ in range(2))
            best, heap, expected = {tuple(a): 0}, [(0, tuple(a))], -1
            while heap:
                cost, state = heappop(heap)
                if cost > best[state]:
                    continue
                if all(x != y for x, y in zip(state, b)):
                    expected = cost
                    break
                for i in range(n):
                    for j in range(i):
                        new = list(state)
                        new[i], new[j] = new[j], new[i]
                        new = tuple(new)
                        if cost + i + j < best.get(new, 10**9):
                            best[new] = cost + i + j
                            heappush(heap, (cost + i + j, new))
            self.assertEqual(solve(a, b), expected)


if __name__ == "__main__":
    unittest.main()
