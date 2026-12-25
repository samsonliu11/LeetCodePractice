import unittest

from helpers import load_solution, rng, timed

module = load_solution("2538-difference-between-maximum-and-minimum-price-sum.py")
solve = module.Solution().maxOutput


def brute(n, edges, price):
    best = 0
    for root in range(n):
        sums, stack = {root: price[root]}, [root]
        while stack:
            node = stack.pop()
            for a, b in edges + [[b, a] for a, b in edges]:
                if a == node and b not in sums:
                    sums[b] = sums[a] + price[b]
                    stack.append(b)
        best = max(best, max(sums.values()) - min(sums.values()))
    return best


def random_tree(random, n, reach):
    names = random.sample(range(n), n)
    return [[names[v], names[random.randint(max(0, v - reach), v - 1)]] for v in range(1, n)]


class DifferenceBetweenMaximumAndMinimumPriceSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(
            solve(6, [[0, 1], [1, 2], [1, 3], [3, 4], [3, 5]], [9, 8, 7, 6, 10, 5]),
            24,
        )
        self.assertEqual(solve(3, [[0, 1], [1, 2]], [1, 1, 1]), 2)

    def test_random(self):
        random = rng()
        self.assertEqual(solve(1, [], [7]), 0)
        for _ in range(800):
            n = random.randint(1, 9)
            edges = random_tree(random, n, random.randint(1, 9))
            price = [random.randint(1, 12) for _ in range(n)]
            self.assertEqual(solve(n, edges, price), brute(n, edges, price))

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, n, [[i, i + 1] for i in range(n - 1)], [10**5] * n)
        self.assertEqual(result, (n - 1) * 10**5)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
