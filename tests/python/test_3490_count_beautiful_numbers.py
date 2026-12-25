import unittest

from helpers import load_solution, rng, timed

module = load_solution("3490-count-beautiful-numbers.py")
solve = module.Solution().beautifulNumbers


class CountBeautifulNumbersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(10, 20), 2)
        self.assertEqual(solve(1, 15), 10)

    def test_random(self):
        random = rng()
        marks = [0]
        for x in range(1, 30001):
            product, total = 1, 0
            for c in str(x):
                product *= int(c)
                total += int(c)
            marks.append(marks[-1] + (product % total == 0))
        for _ in range(300):
            l, r = sorted(random.randint(1, 30000) for _ in range(2))
            self.assertEqual(solve(l, r), marks[r] - marks[l - 1])

    def test_large(self):
        _, seconds = timed(solve, 1, 10**9 - 1)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
