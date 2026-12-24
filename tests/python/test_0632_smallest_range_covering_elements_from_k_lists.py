import unittest

from helpers import load_solution, rng, timed

module = load_solution("0632-smallest-range-covering-elements-from-k-lists.py")
solve = module.Solution().smallestRange


def brute(nums):
    values = sorted({value for row in nums for value in row})
    width, low = min((b - a, a) for a in values for b in values
                     if a <= b and all(any(a <= value <= b for value in row) for row in nums))
    return [low, low + width]


class SmallestRangeCoveringElementsFromKListsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[4, 10, 15, 24, 26], [0, 9, 12, 20], [5, 18, 22, 30]]), [20, 24])
        self.assertEqual(solve([[1, 2, 3], [1, 2, 3], [1, 2, 3]]), [1, 1])
        self.assertEqual(solve([[-100000]]), [-100000, -100000])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            limit = random.choice((5, 20))
            nums = [sorted(random.randint(-limit, limit) for _ in range(random.randint(1, 5)))
                    for _ in range(random.randint(1, 5))]
            self.assertEqual(solve(nums), brute(nums), nums)

    def test_large(self):
        nums = [[i + 3500 * j - 87500 for j in range(50)] for i in range(3500)]
        result, seconds = timed(solve, nums)
        self.assertEqual(result, [-87500, -84001])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
