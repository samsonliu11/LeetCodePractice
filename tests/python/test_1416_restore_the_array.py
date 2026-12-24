import unittest

from helpers import load_solution, rng, timed

module = load_solution("1416-restore-the-array.py")
solve = module.Solution().numberOfArrays


def brute(s, k):
    if not s:
        return 1
    return sum(brute(s[i:], k) for i in range(1, len(s) + 1) if s[0] != "0" and int(s[:i]) <= k)


class RestoreTheArrayTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve("1000", 10000), 1)
        self.assertEqual(solve("1000", 10), 0)
        self.assertEqual(solve("1317", 2000), 8)
        self.assertEqual(solve("9", 8), 0)

    def test_random(self):
        random = rng()
        for _ in range(4000):
            s = random.choice("123456789") + "".join(random.choices("0012345679", k=random.randint(0, 9)))
            k = random.randint(1, 10 ** random.randint(1, 9))
            self.assertEqual(solve(s, k), brute(s, k), (s, k))

    def test_large(self):
        result, seconds = timed(solve, "1" * 100000, 10**9)
        # Up to nine digits always fit, giving a nine-term Fibonacci-like recurrence.
        ways = [1]
        for _ in range(100000):
            ways.append(sum(ways[-9:]) % (10**9 + 7))
        self.assertEqual(result, ways[-1])
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
