import unittest

from helpers import load_solution, rng, timed

module = load_solution("3869-count-fancy-numbers-in-a-range.py")
solve = module.Solution().countFancy


class CountFancyNumbersInARangeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(8, 10), 3)
        self.assertEqual(solve(12340, 12341), 1)
        self.assertEqual(solve(123456788, 123456788), 0)

    def test_random(self):
        random = rng()

        def good(x):
            s = str(x)
            return list(s) == sorted(set(s)) or list(s) == sorted(set(s), reverse=True)

        marks = [0]
        for x in range(1, 40001):
            marks.append(marks[-1] + (good(x) or good(sum(map(int, str(x))))))
        for _ in range(60):
            l, r = sorted(random.randint(1, 40000) for _ in range(2))
            self.assertEqual(solve(l, r), marks[r] - marks[l - 1])

    def test_large(self):
        _, seconds = timed(solve, 1, 10**15)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
