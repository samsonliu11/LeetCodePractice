import unittest
from fractions import Fraction

from helpers import load_solution, rng

module = load_solution("1377-frog-position-after-t-seconds.py")
solve = module.Solution().frogPosition


def brute(n, edges, t, target):
    links = {v: set() for v in range(1, n + 1)}
    for a, b in edges:
        links[a].add(b)
        links[b].add(a)
    states = {(1,): Fraction(1)}
    for _ in range(t):
        after = {}
        for path, chance in states.items():
            options = [path + (to,) for to in links[path[-1]] if to not in path] or [path]
            for option in options:
                after[option] = chance / len(options)
        states = after
    return float(sum(chance for path, chance in states.items() if path[-1] == target))


class FrogPositionAfterTSecondsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve(7, [[1, 2], [1, 3], [1, 7], [2, 4], [2, 6], [3, 5]], 2, 4),
            0.16666666666666666,
        )
        self.assertEqual(
            solve(7, [[1, 2], [1, 3], [1, 7], [2, 4], [2, 6], [3, 5]], 1, 7),
            0.3333333333333333,
        )

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(1, 8)
            names = random.sample(range(1, n + 1), n)
            edges = [[names[v], names[random.randrange(v)]] for v in range(1, n)]
            case = n, edges, random.randint(1, 6), random.randint(1, n)
            self.assertAlmostEqual(solve(*case), brute(*case), delta=1e-9)

    def test_large(self):
        path = [[i, i + 1] for i in range(1, 100)]
        self.assertEqual(solve(100, path, 50, 51), 1.0)
        self.assertEqual(solve(100, path, 50, 50), 0.0)
        star = [[1, i] for i in range(2, 101)]
        self.assertAlmostEqual(solve(100, star, 50, 100), 1 / 99, delta=1e-12)


if __name__ == "__main__":
    unittest.main()
