import unittest
from functools import cache

from helpers import load_solution, rng

module = load_solution("3495-minimum-operations-to-make-array-elements-zero.py")
solve = module.Solution().minOperations


class MinimumOperationsToMakeArrayElementsZeroTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 2], [2, 4]]), 3)
        self.assertEqual(solve([[2, 6]]), 4)

    def test_random(self):
        random = rng()

        @cache
        def fewest(state):
            # state: remaining steps per number, all orders tried.
            if not any(state):
                return 0
            best = 10**9
            for i in range(len(state)):
                for j in range(i):
                    following = list(state)
                    following[i] = max(0, following[i] - 1)
                    following[j] = max(0, following[j] - 1)
                    following = tuple(sorted(following))
                    if following != state:
                        best = min(best, 1 + fewest(following))
            return best

        for _ in range(60):
            queries = []
            expected = 0
            for _ in range(2):
                l = random.choice((random.randint(1, 70), 63, 15, 14, 3, 1))
                r = l + random.randint(1, 4)
                queries.append([l, r])
                expected += fewest(tuple(sorted((x.bit_length() + 1) // 2 for x in range(l, r + 1))))
            self.assertEqual(solve(queries), expected)


if __name__ == "__main__":
    unittest.main()
