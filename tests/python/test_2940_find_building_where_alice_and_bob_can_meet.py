import unittest

from helpers import load_solution, rng, timed

module = load_solution("2940-find-building-where-alice-and-bob-can-meet.py")
solve = module.Solution().leftmostBuildingQueries


def brute(heights, queries):
    def meets(person, building):
        return person == building or person < building and heights[person] < heights[building]
    return [next((j for j in range(len(heights)) if meets(a, j) and meets(b, j)), -1) for a, b in queries]


class FindBuildingWhereAliceAndBobCanMeetTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 4, 8, 5, 2, 7], [[0, 1], [0, 3], [2, 4], [3, 4], [2, 2]]), [2, 5, -1, 5, 2])
        self.assertEqual(solve([5, 3, 8, 2, 6, 1, 4, 6], [[0, 7], [3, 5], [5, 2], [3, 0], [1, 6]]), [7, 6, -1, 4, 6])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n, limit = random.randint(1, 12), random.choice((3, 12))
            heights = [random.randint(1, limit) for _ in range(n)]
            queries = [[a, b] for a in range(n) for b in range(n)]
            self.assertEqual(solve(heights, queries), brute(heights, queries), heights)

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, [*range(n, 1, -1), 10**9], [[i, i + 1] for i in range(n - 2)])
        self.assertEqual(set(result), {n - 1})
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
