import unittest

from helpers import load_solution, rng, timed

module = load_solution("1505-minimum-possible-integer-after-at-most-k-adjacent-swaps-on-digits.py")
solve = module.Solution().minInteger


def brute(num, k):
    seen, level = {num}, {num}
    for _ in range(k):
        level = {s[:i] + s[i + 1] + s[i] + s[i + 2:] for s in level for i in range(len(s) - 1)} - seen
        if not level:
            break
        seen |= level
    return min(seen)


def simulate(num, k):
    result = ""
    while num and k > 0:
        at = num.index(min(num[:k + 1]))
        result, num, k = result + num[at], num[:at] + num[at + 1:], k - at
    return result + num


class MinimumPossibleIntegerAfterAtMostKAdjacentSwapsOnDigitsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('4321', 4), '1342')
        self.assertEqual(solve('100', 1), '010')
        self.assertEqual(solve('36789', 1000), '36789')

    def test_random(self):
        random = rng()
        for _ in range(300):
            num = str(random.randint(1, 9)) + "".join(random.choices("0123456789", k=random.randint(0, 5)))
            k = random.randint(1, 12)
            self.assertEqual(solve(num, k), brute(num, k), (num, k))
        for _ in range(500):
            num = "9" + "".join(random.choices("0123456789", k=random.randint(0, 60)))
            k = random.randint(1, 900)
            self.assertEqual(solve(num, k), simulate(num, k), (num, k))

    def test_large(self):
        num = "9876543210" * 3000
        for k in (10**9, 10**7):
            result, seconds = timed(solve, num, k)
            self.assertEqual(sorted(result), sorted(num))
            self.assertLess(seconds, 5)
        self.assertEqual(solve(num, 10**9), "".join(sorted(num)))


if __name__ == "__main__":
    unittest.main()
