import unittest

from helpers import load_solution, rng, timed

module = load_solution("3245-alternating-groups-iii.py")
solve = module.Solution().numberOfAlternatingGroups


class AlternatingGroupsIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, 1, 1, 0, 1], [[2, 1, 0], [1, 4]]), [2])
        self.assertEqual(solve([0, 0, 1, 0, 1, 1], [[1, 3], [2, 3, 0], [1, 5]]), [2, 0])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(4, 10)
            colors = [i % 2 ^ (random.random() < 0.2) for i in range(n)]
            now, queries, expected = colors[:], [], []
            for _ in range(12):
                if random.random() < 0.5:
                    tile, color = random.randrange(n), random.randint(0, 1)
                    queries.append([2, tile, color])
                    now[tile] = color
                else:
                    size = random.randint(3, n - 1)
                    queries.append([1, size])
                    expected.append(sum(all(now[(s + d) % n] != now[(s + d + 1) % n] for d in range(size - 1))
                                        for s in range(n)))
            self.assertEqual(solve(colors, queries), expected)

    def test_large(self):
        n = 50000
        queries = [[2, i, 0] if i % 2 else [1, 3] for i in range(n)]
        result, seconds = timed(solve, [i % 2 for i in range(n)], queries)
        self.assertEqual(result[0], n)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
