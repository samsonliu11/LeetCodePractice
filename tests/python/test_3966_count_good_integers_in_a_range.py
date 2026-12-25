import unittest

from helpers import load_solution, rng

module = load_solution("3966-count-good-integers-in-a-range.py")
solve = module.Solution().goodIntegers


class CountGoodIntegersInARangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(10, 15, 1), 3)
        self.assertEqual(solve(201, 204, 2), 2)

    def test_random(self):
        random = rng()
        for k in range(10):
            marks = [0]
            for x in range(1, 20001):
                s = list(map(int, str(x)))
                marks.append(marks[-1] + all(abs(a - b) <= k for a, b in zip(s, s[1:])))
            for _ in range(200):
                l, r = sorted(random.randint(10, 20000) for _ in range(2))
                self.assertEqual(solve(l, r, k), marks[r] - marks[l - 1])

    def test_limit(self):
        self.assertEqual(solve(10, 10**15, 9), 10**15 - 9)


if __name__ == "__main__":
    unittest.main()
