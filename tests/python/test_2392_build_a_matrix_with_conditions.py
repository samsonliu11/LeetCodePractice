import unittest

from helpers import load_solution, rng, timed

module = load_solution("2392-build-a-matrix-with-conditions.py")
solve = module.Solution().buildMatrix


def cyclic(k, conditions):
    reach = [[False] * (k + 1) for _ in range(k + 1)]
    for a, b in conditions:
        reach[a][b] = True
    for m in range(1, k + 1):
        for a in range(1, k + 1):
            for b in range(1, k + 1):
                reach[a][b] |= reach[a][m] and reach[m][b]
    return any(reach[v][v] for v in range(k + 1))


def valid(k, rows, cols, matrix):
    place = {value: (r, c) for r, row in enumerate(matrix) for c, value in enumerate(row) if value}
    cells = sum(value != 0 for row in matrix for value in row)
    return (
        len(matrix) == k and all(len(row) == k for row in matrix)
        and cells == k and sorted(place) == list(range(1, k + 1))
        and all(place[a][0] < place[b][0] for a, b in rows)
        and all(place[a][1] < place[b][1] for a, b in cols)
    )


class BuildAMatrixWithConditionsTest(unittest.TestCase):
    def test_examples(self):
        rows, cols = [[1, 2], [3, 2]], [[2, 1], [3, 2]]
        self.assertTrue(valid(3, rows, cols, solve(3, rows, cols)))
        self.assertEqual(solve(3, [[1, 2], [2, 3], [3, 1], [2, 3]], [[2, 1]]), [])

    def test_random(self):
        random = rng()
        impossible = 0
        for _ in range(1500):
            k = random.randint(2, 6)
            rows, cols = (
                [random.sample(range(1, k + 1), 2) for _ in range(random.randint(1, 5))] for _ in range(2)
            )
            result = solve(k, rows, cols)
            if cyclic(k, rows) or cyclic(k, cols):
                impossible += 1
                self.assertEqual(result, [])
            else:
                self.assertTrue(valid(k, rows, cols, result))
        self.assertTrue(200 < impossible < 1300)

    def test_large(self):
        chain = [[v, v + 1] for v in range(1, 400)] * 25
        result, seconds = timed(solve, 400, chain, [[b, a] for a, b in chain])
        self.assertEqual([row.index(v + 1) for v, row in enumerate(result)], list(range(399, -1, -1)))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
