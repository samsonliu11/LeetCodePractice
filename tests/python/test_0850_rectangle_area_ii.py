import unittest

from helpers import load_solution, rng, timed

module = load_solution("0850-rectangle-area-ii.py")
solve = module.Solution().rectangleArea


def brute(rectangles):
    return len({(x, y) for x1, y1, x2, y2 in rectangles for x in range(x1, x2) for y in range(y1, y2)})


def random_rectangles(random, count, limit):
    result = []
    for _ in range(count):
        x1, x2 = sorted(random.sample(range(limit + 1), 2))
        y1, y2 = sorted(random.sample(range(limit + 1), 2))
        result.append([x1, y1, x2, y2])
    return result


class RectangleAreaIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 0, 2, 2], [1, 0, 2, 3], [1, 0, 3, 1]]), 6)
        self.assertEqual(solve([[0, 0, 10**9, 10**9]]), 49)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            rectangles = random_rectangles(random, random.randint(1, 8), random.choice((4, 12)))
            self.assertEqual(solve(rectangles), brute(rectangles), rectangles)
            # Scaling both axes multiplies the exact area.
            scaled = [[10**7 * v for v in r] for r in rectangles]
            self.assertEqual(solve(scaled), brute(rectangles) * 10**14 % (10**9 + 7))

    def test_large(self):
        nested = [[i, i, 10**9 - i, 10**9 - i] for i in range(200)]
        result, seconds = timed(solve, nested)
        self.assertEqual(result, 49)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
