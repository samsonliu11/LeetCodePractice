import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("1203-sort-items-by-groups-respecting-dependencies.py")
solve = module.Solution().sortItems


def valid(order, n, group, before):
    if sorted(order) != list(range(n)):
        return False
    position = {item: i for i, item in enumerate(order)}
    if any(position[b] > position[item] for item in range(n) for b in before[item]):
        return False
    for g in set(group) - {-1}:
        places = [position[item] for item in range(n) if group[item] == g]
        if max(places) - min(places) + 1 != len(places):
            return False
    return True


class SortItemsByGroupsRespectingDependenciesTest(unittest.TestCase):
    def test_examples(self):
        group = [-1, -1, 1, 0, 0, 1, 0, -1]
        before = [[], [6], [5], [6], [3, 6], [], [], []]
        self.assertTrue(valid(solve(8, 2, group, before), 8, group, before))
        self.assertEqual(solve(8, 2, group, [[], [6], [5], [6], [3], [], [4], []]), [])

    def test_random(self):
        random = rng()
        outcomes = set()
        for _ in range(600):
            n = random.randint(1, 5)
            m = random.randint(1, n)
            group = [random.randint(-1, m - 1) for _ in range(n)]
            before = [[b for b in range(n) if b != item and random.random() < 0.2] for item in range(n)]
            order = solve(n, m, group, before)
            possible = any(valid(candidate, n, group, before) for candidate in permutations(range(n)))
            outcomes.add(possible)
            self.assertTrue(valid(order, n, group, before) if possible else order == [])
        self.assertEqual(outcomes, {True, False})

    def test_large(self):
        n = 30000
        before = [[]] + [[item - 1] for item in range(1, n)]
        order, seconds = timed(solve, n, n // 3, [item // 3 for item in range(n)], before)
        self.assertEqual(order, list(range(n)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
