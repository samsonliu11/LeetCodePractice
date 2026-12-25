import unittest

from helpers import load_solution, rng, timed

module = load_solution("1563-stone-game-v.py")
solve = module.Solution().stoneGameV


class StoneGameVTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 2, 3, 4, 5, 5]), 18)
        self.assertEqual(solve([7, 7, 7, 7, 7, 7, 7]), 28)
        self.assertEqual(solve([4]), 0)

    def test_random(self):
        random = rng()

        def play(v):
            best = 0
            for i in range(1, len(v)):
                a, b = sum(v[:i]), sum(v[i:])
                if a <= b:
                    best = max(best, a + play(v[:i]))
                if b <= a:
                    best = max(best, b + play(v[i:]))
            return best

        for _ in range(300):
            v = [random.randint(1, 6) for _ in range(random.randint(1, 9))]
            self.assertEqual(solve(v), play(v))

    def test_large(self):
        _, seconds = timed(solve, [1] * 500)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
