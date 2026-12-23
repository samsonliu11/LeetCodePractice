import unittest

from helpers import load_solution, rng, timed

module = load_solution("2251-number-of-flowers-in-full-bloom.py")
solve = module.Solution().fullBloomFlowers


class NumberOfFlowersInFullBloomTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[1, 6], [3, 7], [9, 12], [4, 13]], [2, 3, 7, 11]), [1, 2, 2, 2])
        self.assertEqual(solve([[1, 10], [3, 3]], [3, 3, 2]), [2, 2, 1])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            flowers = []
            for _ in range(random.randint(1, 8)):
                start = random.randint(1, 10)
                flowers.append([start, random.randint(start, 12)])
            people = [random.randint(1, 14) for _ in range(random.randint(1, 8))]
            expected = [sum(start <= time <= end for start, end in flowers) for time in people]
            self.assertEqual(solve(flowers, people), expected)

    def test_large(self):
        n = 50000
        flowers = [[i + 1, 10**9 - i] for i in range(n)]
        result, seconds = timed(solve, flowers, [n, 1, 10**9, 10**9 - 1] * (n // 4))
        self.assertEqual(result[:4], [n, 1, 1, 2])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
