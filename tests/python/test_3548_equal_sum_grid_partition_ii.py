import unittest

from helpers import load_solution, rng

module = load_solution("3548-equal-sum-grid-partition-ii.py")
solve = module.Solution().canPartitionGrid


class EqualSumGridPartitionIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 4], [2, 3]]), True)
        self.assertEqual(solve([[1, 2], [3, 4]]), True)
        self.assertEqual(solve([[1, 2, 4], [2, 3, 5]]), False)
        self.assertEqual(solve([[4, 1, 8], [3, 2, 6]]), False)

    def test_random(self):
        random = rng()

        def connected(cells):
            todo, left = [cells[0]], set(cells[1:])
            while todo:
                r, c = todo.pop()
                for near in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    if near in left:
                        left.remove(near)
                        todo.append(near)
            return not left

        def possible(grid):
            m, n = len(grid), len(grid[0])
            cells = [(r, c) for r in range(m) for c in range(n)]
            total = sum(map(sum, grid))
            for cut in range(1, m):
                parts = [[p for p in cells if p[0] < cut], [p for p in cells if p[0] >= cut]]
                sums = [sum(grid[r][c] for r, c in part) for part in parts]
                if sums[0] == sums[1]:
                    return True
                for side, part in enumerate(parts):
                    for r, c in part:
                        rest = [p for p in part if p != (r, c)]
                        if rest and sums[side] - grid[r][c] == sums[1 - side] and connected(rest):
                            return True
            return False

        outcomes = set()
        for _ in range(600):
            m, n = random.choice([(1, 5), (5, 1), (2, 3), (3, 2), (3, 3), (4, 2), (1, 2)])
            grid = [[random.randint(1, 9) for _ in range(n)] for _ in range(m)]
            expected = possible(grid) or possible(list(zip(*grid)))
            outcomes.add(expected)
            self.assertEqual(solve(grid), expected)
        self.assertEqual(len(outcomes), 2)


if __name__ == "__main__":
    unittest.main()
