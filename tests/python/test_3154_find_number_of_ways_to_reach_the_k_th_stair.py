import unittest

from helpers import load_solution

module = load_solution("3154-find-number-of-ways-to-reach-the-k-th-stair.py")
solve = module.Solution().waysToReachStair


class FindNumberOfWaysToReachTheKThStairTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(0), 2)
        self.assertEqual(solve(1), 4)

    def test_small(self):
        limit = 60

        def walk(at, jump, stepped, goal):
            if at > goal + 1:
                return 0
            total = at == goal
            if at and not stepped:
                total += walk(at - 1, jump, True, goal)
            return total + walk(at + 2**jump, jump + 1, False, goal)

        for goal in range(limit):
            self.assertEqual(solve(goal), walk(1, 0, False, goal))


if __name__ == "__main__":
    unittest.main()
