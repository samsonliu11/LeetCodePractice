import unittest

from helpers import load_solution, rng, timed

module = load_solution("1542-find-longest-awesome-substring.py")
solve = module.Solution().longestAwesome


def brute(s):
    return max(j - i for i in range(len(s)) for j in range(i + 1, len(s) + 1)
               if sum(s[i:j].count(d) % 2 for d in set(s[i:j])) <= 1)


class FindLongestAwesomeSubstringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('3242415'), 5)
        self.assertEqual(solve('12345678'), 1)
        self.assertEqual(solve('213123'), 6)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            digits = random.choice(("01", "0123", "0123456789"))
            s = "".join(random.choices(digits, k=random.randint(1, 14)))
            self.assertEqual(solve(s), brute(s), s)

    def test_large(self):
        n = 10**5
        result, seconds = timed(solve, "0123456789" * (n // 10))
        self.assertEqual(result, n)
        self.assertLess(seconds, 2)
        self.assertEqual(solve("0" * (n - 3) + "123"), n - 3)


if __name__ == "__main__":
    unittest.main()
