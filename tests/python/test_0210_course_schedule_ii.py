import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("0210-course-schedule-ii.py")
solve = module.Solution().findOrder


def valid(order, n, prerequisites):
    position = {course: i for i, course in enumerate(order)}
    return sorted(order) == list(range(n)) and all(position[b] < position[a] for a, b in prerequisites)


class CourseScheduleIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(2, [[1, 0]]), [0, 1])
        self.assertTrue(valid(solve(4, [[1, 0], [2, 0], [3, 1], [3, 2]]), 4, [[1, 0], [2, 0], [3, 1], [3, 2]]))
        self.assertEqual(solve(1, []), [0])
        self.assertEqual(solve(2, [[0, 1], [1, 0]]), [])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 5)
            pairs = [[a, b] for a in range(n) for b in range(n) if a != b]
            prerequisites = random.sample(pairs, random.randint(0, min(len(pairs), 6)))
            order = solve(n, prerequisites)
            possible = any(valid(candidate, n, prerequisites) for candidate in permutations(range(n)))
            self.assertTrue(valid(order, n, prerequisites) if possible else order == [])

    def test_large(self):
        n = 2000
        dense = [[a, b] for a in range(n) for b in range(max(0, a - 200), a)]
        order, seconds = timed(solve, n, dense)
        self.assertEqual(order, list(range(n)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
