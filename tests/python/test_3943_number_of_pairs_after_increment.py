import unittest

from helpers import load_solution, rng, timed

module = load_solution("3943-number-of-pairs-after-increment.py")
solve = module.Solution().numberOfPairs


class NumberOfPairsAfterIncrementTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2], [3, 4], [[2, 5], [1, 0, 0, 2], [2, 5]]), [2, 1])
        self.assertEqual(solve([1, 1], [2, 2, 3], [[2, 4], [1, 0, 1, 1], [2, 4]]), [2, 6])
        self.assertEqual(solve([2, 5, 8, 4], [1, 3, 8], [[2, 9], [1, 1, 2, 1], [2, 10]]), [1, 0])

    def test_random(self):
        random = rng()
        for _ in range(60):
            n = random.randint(1, 12)
            a = [random.randint(1, 9) for _ in range(random.randint(1, 5))]
            b = [random.randint(1, 9) for _ in range(n)]
            queries, now, expected = [], b[:], []
            for _ in range(random.choice((5, 400))):
                if random.random() < 0.5:
                    x, y = sorted(random.randrange(n) for _ in range(2))
                    value = random.randint(1, 3)
                    queries.append([1, x, y, value])
                    now[x:y + 1] = [v + value for v in now[x:y + 1]]
                else:
                    total = random.choice(a) + random.choice(now) + random.randint(0, 1)
                    queries.append([2, total])
                    expected.append(sum(p + q == total for p in a for q in now))
            self.assertEqual(solve(a, b, queries), expected)

    def test_large(self):
        random = rng()
        n = 50000
        queries = []
        for i in range(50000):
            x, y = sorted(random.randrange(n) for _ in range(2))
            queries.append([1, x, y, random.randint(1, 10**5)] if i % 2 else [2, random.randint(1, 10**9)])
        _, seconds = timed(solve, [1, 2, 3, 4, 5], [random.randint(1, 10**5) for _ in range(n)], queries)
        self.assertLess(seconds, 15)


if __name__ == "__main__":
    unittest.main()
