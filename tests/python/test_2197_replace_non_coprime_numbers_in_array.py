import unittest
from math import gcd

from helpers import load_solution, rng

module = load_solution("2197-replace-non-coprime-numbers-in-array.py")
solve = module.Solution().replaceNonCoprimes


class ReplaceNonCoprimeNumbersInArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([6, 4, 3, 2, 7, 6, 2]), [12, 7, 6])
        self.assertEqual(solve([2, 2, 1, 1, 3, 3, 3]), [2, 1, 1, 3])

    def test_random(self):
        random = rng()
        for _ in range(500):
            nums = [random.choice((1, 2, 3, 4, 5, 6, 7, 10, 11, 13)) for _ in range(random.randint(1, 12))]
            now = nums[:]
            while pairs := [i for i in range(len(now) - 1) if gcd(now[i], now[i + 1]) > 1]:
                i = random.choice(pairs)
                now[i:i + 2] = [now[i] * now[i + 1] // gcd(now[i], now[i + 1])]
            self.assertEqual(solve(nums), now)


if __name__ == "__main__":
    unittest.main()
