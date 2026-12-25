import unittest

from helpers import load_solution, rng

module = load_solution("3753-total-waviness-of-numbers-in-range-ii.py")
solve = module.Solution().totalWaviness


class TotalWavinessOfNumbersInRangeIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(120, 130), 3)
        self.assertEqual(solve(198, 202), 3)
        self.assertEqual(solve(4848, 4848), 2)

    def test_random(self):
        random = rng()
        sums = [0]
        for x in range(1, 40001):
            s = str(x)
            sums.append(sums[-1] + sum(b > max(a, c) or b < min(a, c) for a, b, c in zip(s, s[1:], s[2:])))
        for _ in range(3000):
            a, b = sorted(random.randint(1, 40000) for _ in range(2))
            self.assertEqual(solve(a, b), sums[b] - sums[a - 1])


if __name__ == "__main__":
    unittest.main()
