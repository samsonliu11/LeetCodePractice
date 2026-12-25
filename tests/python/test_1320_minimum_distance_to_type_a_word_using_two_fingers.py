import unittest

from helpers import load_solution, rng, timed

module = load_solution("1320-minimum-distance-to-type-a-word-using-two-fingers.py")
solve = module.Solution().minimumDistance


def brute(word):
    """Assign every letter to one of the two fingers."""
    best = float("inf")
    for mask in range(1 << len(word)):
        total = 0
        for finger in (0, 1):
            keys = [divmod(ord(c) - 65, 6) for i, c in enumerate(word) if mask >> i & 1 == finger]
            total += sum(abs(a - c) + abs(b - d) for (a, b), (c, d) in zip(keys, keys[1:]))
        best = min(best, total)
    return best


class MinimumDistanceToTypeAWordUsingTwoFingersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('CAKE'), 3)
        self.assertEqual(solve('HAPPY'), 6)

    def test_random(self):
        random = rng()
        for _ in range(250):
            word = "".join(chr(65 + random.randrange(26)) for _ in range(random.randint(2, 9)))
            self.assertEqual(solve(word), brute(word), word)

    def test_large(self):
        result, seconds = timed(solve, "AZ" * 150)
        self.assertEqual(result, 0)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
