import unittest
from functools import lru_cache

from helpers import load_solution, rng, timed

module = load_solution("2136-earliest-possible-day-of-full-bloom.py")
solve = module.Solution().earliestFullBloom


def brute(plant, grow):
    """Choose the seed to work on day by day, interleaving allowed."""
    @lru_cache(None)
    def best(left, day):
        options = [0] if not any(left) else []
        for i, days in enumerate(left):
            if days:
                rest = best(left[:i] + (days - 1,) + left[i + 1:], day + 1)
                options.append(max(rest, day + 1 + grow[i] if days == 1 else 0))
        return min(options)

    return best(tuple(plant), 0)


class EarliestPossibleDayOfFullBloomTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 4, 3], [2, 3, 1]), 9)
        self.assertEqual(solve([1, 2, 3, 2], [2, 1, 2, 1]), 9)
        self.assertEqual(solve([1], [1]), 2)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 4)
            plant = [random.randint(1, 3) for _ in range(n)]
            grow = [random.randint(1, 8) for _ in range(n)]
            self.assertEqual(solve(plant, grow), brute(plant, grow))

    def test_large(self):
        result, seconds = timed(solve, [10**4] * 10**5, [10**4] * 10**5)
        self.assertEqual(result, 10**9 + 10**4)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
