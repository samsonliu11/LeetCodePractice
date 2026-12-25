import unittest

from helpers import load_solution, rng, timed

module = load_solution("0546-remove-boxes.py")
solve = module.Solution().removeBoxes


def brute(boxes, known):
    """Try every maximal or partial removal on the explicit row."""
    if boxes not in known:
        known[boxes] = max((((j - i) ** 2 + brute(boxes[:i] + boxes[j:], known))
                            for i in range(len(boxes)) for j in range(i + 1, len(boxes) + 1)
                            if len(set(boxes[i:j])) == 1), default=0)
    return known[boxes]


class RemoveBoxesTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2, 2, 2, 3, 4, 3, 1]), 23)
        self.assertEqual(solve([1, 1, 1]), 9)
        self.assertEqual(solve([1]), 1)

    def test_random(self):
        random, known = rng(), {}
        for _ in range(300):
            boxes = [random.randint(1, 3) for _ in range(random.randint(1, 9))]
            self.assertEqual(solve(boxes), brute(tuple(boxes), known), boxes)

    def test_large(self):
        random = rng()
        self.assertEqual(solve([1] * 100), 10000)
        boxes = [random.randint(1, 4) for _ in range(100)]
        result, seconds = timed(solve, boxes)
        self.assertGreaterEqual(result, 100)
        self.assertLess(seconds, 10)
        self.assertEqual(solve([1, 2] * 50), 50 + 50 * 50)


if __name__ == "__main__":
    unittest.main()
