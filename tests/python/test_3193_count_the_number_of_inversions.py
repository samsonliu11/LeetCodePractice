import unittest
from itertools import permutations

from helpers import load_solution, rng, timed

module = load_solution("3193-count-the-number-of-inversions.py")
solve = module.Solution().numberOfPermutations


class CountTheNumberOfInversionsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(3, [[2, 2], [0, 0]]), 2)
        self.assertEqual(solve(3, [[2, 2], [1, 1], [0, 0]]), 1)
        self.assertEqual(solve(2, [[0, 0], [1, 0]]), 1)

    def test_random(self):
        random = rng()
        for _ in range(200):
            n = random.randint(2, 6)
            model = random.sample(range(n), n)

            def inversions(perm, end):
                return sum(perm[i] > perm[j] for j in range(end + 1) for i in range(j))

            ends = {n - 1} | set(random.sample(range(n), random.randint(0, 2)))
            requirements = [[e, inversions(model, e) if random.random() < 0.8 else random.randint(0, 5)] for e in ends]
            expected = sum(all(inversions(p, e) == c for e, c in requirements) for p in permutations(range(n)))
            self.assertEqual(solve(n, requirements), expected)

    def test_large(self):
        _, seconds = timed(solve, 300, [[299, 400]])
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
