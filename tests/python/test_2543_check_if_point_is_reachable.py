import unittest

from helpers import load_solution

module = load_solution("2543-check-if-point-is-reachable.py")
solve = module.Solution().isReachable


class CheckIfPointIsReachableTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(6, 9), False)
        self.assertEqual(solve(4, 7), True)

    def test_grid(self):
        limit = 160
        seen, stack = {(1, 1)}, [(1, 1)]
        while stack:
            x, y = stack.pop()
            for a, b in ((x, y - x), (x - y, y), (2 * x, y), (x, 2 * y)):
                if 0 < a <= limit and 0 < b <= limit and (a, b) not in seen:
                    seen.add((a, b))
                    stack.append((a, b))
        for x in range(1, 41):
            for y in range(1, 41):
                self.assertEqual(solve(x, y), (x, y) in seen)


if __name__ == "__main__":
    unittest.main()
