import unittest

from helpers import load_solution, rng, timed

module = load_solution("4007-widest-possible-fence.py")
solve = module.Solution().maximumWidth


class WidestPossibleFenceTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2, 5, 7, 5, 4, 2, 1]), 4)
        self.assertEqual(solve([2, 3, 7]), 1)

    def test_random(self):
        random = rng()

        def build(left, height):
            if not left:
                return 0
            first, rest = left[0], left[1:]
            best = build(rest, height)
            if first == height:
                best = max(best, 1 + build(rest, height))
            for i, x in enumerate(rest):
                if first + x == height:
                    best = max(best, 1 + build(rest[:i] + rest[i + 1:], height))
            return best

        for _ in range(150):
            planks = [random.randint(1, 6) for _ in range(random.randint(1, 8))]
            self.assertEqual(solve(planks), max(build(planks, h) for h in range(1, 13)))

    def test_large(self):
        _, seconds = timed(solve, [i * i + 1 for i in range(1000)])
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
