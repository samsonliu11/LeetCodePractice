import unittest
from math import comb

from helpers import load_solution, rng, timed

module = load_solution("1444-number-of-ways-of-cutting-a-pizza.py")
solve = module.Solution().ways


def brute(pizza, k):
    if not any("A" in row for row in pizza):
        return 0
    if k == 1:
        return 1
    total = 0
    for r in range(1, len(pizza)):
        if any("A" in row for row in pizza[:r]):
            total += brute(pizza[r:], k - 1)
    for c in range(1, len(pizza[0])):
        if any("A" in row[:c] for row in pizza):
            total += brute([row[c:] for row in pizza], k - 1)
    return total


class NumberOfWaysOfCuttingAPizzaTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['A..', 'AAA', '...'], 3), 3)
        self.assertEqual(solve(['A..', 'AA.', '...'], 3), 1)
        self.assertEqual(solve(['A..', 'A..', '...'], 1), 1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            rows, cols = random.randint(1, 5), random.randint(1, 5)
            cells = random.choice(("A.", "A..", "A....."))
            pizza = ["".join(random.choices(cells, k=cols)) for _ in range(rows)]
            k = random.randint(1, 5)
            self.assertEqual(solve(pizza, k), brute(pizza, k), (pizza, k))

    def test_large(self):
        result, seconds = timed(solve, ["A" * 50] * 50, 10)
        # Choose how many of the 9 cuts are horizontal, their order and the positions.
        expected = sum(comb(9, i) * comb(49, i) * comb(49, 9 - i) for i in range(10))
        self.assertEqual(result, expected % (10**9 + 7))
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
