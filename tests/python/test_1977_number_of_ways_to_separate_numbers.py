import unittest

from helpers import load_solution, rng, timed

module = load_solution("1977-number-of-ways-to-separate-numbers.py")
solve = module.Solution().numberOfCombinations


def brute(num, low=1):
    if not num:
        return 1
    return sum(brute(num[i:], int(num[:i])) for i in range(1, len(num) + 1) if num[0] != "0" and int(num[:i]) >= low)


class NumberOfWaysToSeparateNumbersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual([solve("327"), solve("094"), solve("0"), solve("9")], [2, 0, 0, 1])

    def test_random(self):
        random = rng()
        for _ in range(2000):
            digits = random.choice(("01", "12", "0123456789", "1"))
            num = "".join(random.choices(digits, k=random.randint(1, 12)))
            self.assertEqual(solve(num), brute(num), num)

    def test_large(self):
        n = 3500
        # With equal digits the lists are exactly the partitions of n.
        partitions = [1] + [0] * n
        for part in range(1, n + 1):
            for total in range(part, n + 1):
                partitions[total] = (partitions[total] + partitions[total - part]) % (10**9 + 7)
        result, seconds = timed(solve, "1" * n)
        self.assertEqual(result, partitions[n])
        self.assertLess(seconds, 10)


if __name__ == "__main__":
    unittest.main()
