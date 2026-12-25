import unittest

from helpers import load_solution, rng, timed

module = load_solution("3045-count-prefix-and-suffix-pairs-ii.py")
solve = module.Solution().countPrefixSuffixPairs


class CountPrefixAndSuffixPairsIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['a', 'aba', 'ababa', 'aa']), 4)
        self.assertEqual(solve(['pa', 'papa', 'ma', 'mama']), 2)
        self.assertEqual(solve(['abab', 'ab']), 0)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            words = ["".join(random.choices("ab", k=random.randint(1, 6)))
                     for _ in range(random.randint(1, 12))]
            expected = sum(b.startswith(a) and b.endswith(a)
                           for j, b in enumerate(words) for a in words[:j])
            self.assertEqual(solve(words), expected, words)

    def test_large(self):
        result, seconds = timed(solve, ["aaaaa"] * 10**5)
        self.assertEqual(result, 10**5 * (10**5 - 1) // 2)
        self.assertLess(seconds, 3)
        self.assertEqual(solve(["a", "a" * 10**5, "b" * 10**5]), 1)


if __name__ == "__main__":
    unittest.main()
