import unittest
from itertools import product

from helpers import load_solution, rng, timed

module = load_solution("3579-minimum-steps-to-convert-string-with-operations.py")
solve = module.Solution().minOperations


class MinimumStepsToConvertStringWithOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('abcdf', 'dacbe'), 4)
        self.assertEqual(solve('abceded', 'baecfef'), 4)
        self.assertEqual(solve('abcdef', 'fedabc'), 2)

    def test_random(self):
        random = rng()

        def direct(a, b):
            # Try every set of disjoint swaps, then replace what is still wrong.
            def go(i, letters, used):
                if i == len(letters):
                    return sum(x != y for x, y in zip(letters, b))
                least = go(i + 1, letters, used)
                if i not in used:
                    for j in range(i + 1, len(letters)):
                        if j not in used:
                            swapped = letters[:]
                            swapped[i], swapped[j] = swapped[j], swapped[i]
                            least = min(least, 1 + go(i + 1, swapped, used | {i, j}))
                return least
            return min(go(0, list(a), frozenset()), 1 + go(0, list(a[::-1]), frozenset()))

        for _ in range(80):
            n = random.randint(1, 6)
            a, b = ("".join(random.choices("abc", k=n)) for _ in range(2))
            expected = n
            for cuts in product((0, 1), repeat=n - 1):
                edges = [0] + [i + 1 for i, cut in enumerate(cuts) if cut] + [n]
                expected = min(expected, sum(direct(a[i:j], b[i:j]) for i, j in zip(edges, edges[1:])))
            self.assertEqual(solve(a, b), expected)

    def test_large(self):
        _, seconds = timed(solve, "abcde" * 20, "edcba" * 20)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
