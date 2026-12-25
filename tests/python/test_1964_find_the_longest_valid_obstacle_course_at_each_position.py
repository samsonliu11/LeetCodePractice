import unittest

from helpers import load_solution, rng

module = load_solution("1964-find-the-longest-valid-obstacle-course-at-each-position.py")
solve = module.Solution().longestObstacleCourseAtEachPosition


class FindTheLongestValidObstacleCourseAtEachPositionTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 2]), [1, 2, 3, 3])
        self.assertEqual(solve([2, 2, 1]), [1, 2, 1])
        self.assertEqual(solve([3, 1, 5, 6, 4, 2]), [1, 1, 2, 3, 2, 2])

    def test_random(self):
        random = rng()
        for _ in range(400):
            heights = [random.randint(1, 6) for _ in range(random.randint(1, 15))]
            expected = []
            for i, h in enumerate(heights):
                expected.append(1 + max((expected[j] for j in range(i) if heights[j] <= h), default=0))
            self.assertEqual(solve(heights), expected)


if __name__ == "__main__":
    unittest.main()
