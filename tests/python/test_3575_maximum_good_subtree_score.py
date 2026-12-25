import unittest

from helpers import load_solution, rng, timed

module = load_solution("3575-maximum-good-subtree-score.py")
solve = module.Solution().goodSubtreeSum


class MaximumGoodSubtreeScoreTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 3], [-1, 0]), 8)
        self.assertEqual(solve([1, 5, 2], [-1, 0, 0]), 15)
        self.assertEqual(solve([34, 1, 2], [-1, 0, 1]), 42)
        self.assertEqual(solve([3, 22, 5], [-1, 0, 1]), 18)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 8)
            vals = [random.randint(1, random.choice((9, 99, 9999))) for _ in range(n)]
            names = [0] + random.sample(range(1, n), n - 1)
            par = [-1] * n
            for v in range(1, n):
                par[names[v]] = names[random.randrange(v)]
            expected = 0
            for root in range(n):
                inside = []
                for v in range(n):
                    x = v
                    while x not in (-1, root):
                        x = par[x]
                    if x == root:
                        inside.append(vals[v])
                best = 0
                for mask in range(1 << len(inside)):
                    chosen = [value for i, value in enumerate(inside) if mask >> i & 1]
                    digits = "".join(map(str, chosen))
                    if len(set(digits)) == len(digits):
                        best = max(best, sum(chosen))
                expected += best
            self.assertEqual(solve(vals, par), expected, (vals, par))

    def test_large(self):
        random = rng(1)
        vals = [random.choice((1, 10, 100, 1000)) * random.randint(1, 9) % 10**6 or 1 for _ in range(500)]
        for par in (list(range(-1, 499)), [-1] + [(v - 1) // 2 for v in range(1, 500)]):
            _, seconds = timed(solve, [random.randint(1, 99) for _ in vals], par)
            self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
