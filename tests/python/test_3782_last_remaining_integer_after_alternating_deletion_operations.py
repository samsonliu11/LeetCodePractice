import unittest

from helpers import load_solution

module = load_solution("3782-last-remaining-integer-after-alternating-deletion-operations.py")
solve = module.Solution().lastInteger


class LastRemainingIntegerAfterAlternatingDeletionOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(8), 3)
        self.assertEqual(solve(5), 1)
        self.assertEqual(solve(1), 1)

    def test_small(self):
        for n in range(1, 700):
            numbers, turn = list(range(1, n + 1)), 0
            while len(numbers) > 1:
                numbers = numbers[::-1][::2][::-1] if turn else numbers[::2]
                turn ^= 1
            self.assertEqual(solve(n), numbers[0])


if __name__ == "__main__":
    unittest.main()
