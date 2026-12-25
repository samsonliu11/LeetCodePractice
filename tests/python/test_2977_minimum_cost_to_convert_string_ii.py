import unittest

from helpers import load_solution, rng, timed

module = load_solution("2977-minimum-cost-to-convert-string-ii.py")
solve = module.Solution().minimumCost


class MinimumCostToConvertStringIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcd', 'acbe', ['a', 'b', 'c', 'c', 'e', 'd'], ['b', 'c', 'b', 'e', 'b', 'e'], [2, 5, 5, 1, 2, 20]), 28)
        self.assertEqual(solve('abcdefgh', 'acdeeghh', ['bcd', 'fgh', 'thh'], ['cde', 'thh', 'ghh'], [1, 3, 5]), 9)
        self.assertEqual(solve('abcdefgh', 'addddddd', ['bcd', 'defgh'], ['ddd', 'ddddd'], [100, 1578]), -1)

    def test_random(self):
        random = rng()
        possible = 0
        for _ in range(600):
            n = random.randint(1, 5)
            source, target = ("".join(random.choices("ab", k=n)) for _ in range(2))
            rules = []
            for _ in range(random.randint(1, 6)):
                size = random.randint(1, min(n, 3))
                a, b = ("".join(random.choices("ab", k=size)) for _ in range(2))
                if a != b:
                    rules.append((a, b, random.randint(1, 9)))
            if not rules:
                continue

            def convert(a, b):
                # Bellman-Ford over whole strings of one range.
                reach = {a: 0}
                for _ in range(8):
                    for x, y, price in rules:
                        if x in reach:
                            reach[y] = min(reach.get(y, 10**9), reach[x] + price)
                return reach.get(b, 10**9)

            def best(i):
                if i == n:
                    return 0
                return min(convert(source[i:j], target[i:j]) + best(j) for j in range(i + 1, n + 1))

            expected = best(0)
            possible += expected < 10**9
            self.assertEqual(solve(source, target, *map(list, zip(*rules))), expected if expected < 10**9 else -1)
        self.assertGreater(possible, 100)

    def test_large(self):
        original = ["a" * i for i in range(1, 101)]
        changed = ["b" * i for i in range(1, 101)]
        result, seconds = timed(solve, "a" * 1000, "b" * 1000, original, changed, [1] * 100)
        self.assertEqual(result, 10)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
