import unittest

from helpers import load_solution, rng, timed

module = load_solution("3213-construct-string-with-minimum-cost.py")
solve = module.Solution().minimumCost


class ConstructStringWithMinimumCostTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcdef', ['abdef', 'abc', 'd', 'def', 'ef'], [100, 1, 1, 10, 5]), 7)
        self.assertEqual(solve('aaaa', ['z', 'zz', 'zzz'], [1, 10, 100]), -1)

    def test_random(self):
        random = rng()
        possible = 0
        for _ in range(1500):
            target = "".join(random.choices("ab", k=random.randint(1, 10)))
            words = ["".join(random.choices("ab", k=random.randint(1, min(4, len(target))))) for _ in range(random.randint(1, 6))]
            costs = [random.randint(1, 9) for _ in words]
            best = [0] + [10**9] * len(target)
            for i in range(len(target)):
                for word, cost in zip(words, costs):
                    if target.startswith(word, i):
                        best[i + len(word)] = min(best[i + len(word)], best[i] + cost)
            expected = best[-1] if best[-1] < 10**9 else -1
            possible += expected > 0
            self.assertEqual(solve(target, words, costs), expected)
        self.assertGreater(possible, 200)

    def test_large(self):
        words = ["a" * i for i in range(1, 316)]
        result, seconds = timed(solve, "a" * 50000, words, [1] * 315)
        self.assertEqual(result, 159)
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
