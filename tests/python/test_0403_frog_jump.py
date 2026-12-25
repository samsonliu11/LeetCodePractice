import unittest

from helpers import load_solution, rng, timed

module = load_solution("0403-frog-jump.py")
solve = module.Solution().canCross


def brute(stones, at=0, last=0):
    if at == stones[-1]:
        return True
    return any(at + jump in stones and brute(stones, at + jump, jump)
               for jump in (last - 1, last, last + 1) if jump > 0)


class FrogJumpTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, 1, 3, 5, 6, 8, 12, 17]), True)
        self.assertEqual(solve([0, 1, 2, 3, 4, 8, 9, 11]), False)

    def test_random(self):
        random = rng()
        for _ in range(2000):
            stones = [0] + sorted(random.sample(range(1, 20), random.randint(1, 14)))
            self.assertEqual(solve(stones), brute(stones), stones)

    def test_large(self):
        result, seconds = timed(solve, list(range(2000)))
        self.assertTrue(result)
        self.assertLess(seconds, 3)
        self.assertFalse(solve([0, 2**31 - 1]))


if __name__ == "__main__":
    unittest.main()
