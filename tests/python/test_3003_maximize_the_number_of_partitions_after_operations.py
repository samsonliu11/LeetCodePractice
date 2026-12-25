import unittest

from helpers import load_solution, rng, timed

module = load_solution("3003-maximize-the-number-of-partitions-after-operations.py")
solve = module.Solution().maxPartitionsAfterOperations


class MaximizeTheNumberOfPartitionsAfterOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('accca', 2), 3)
        self.assertEqual(solve('aabaab', 3), 1)
        self.assertEqual(solve('xxyz', 1), 4)

    def test_random(self):
        random = rng()

        def partitions(t, k):
            count, seen = 1, set()
            for c in t:
                if len(seen | {c}) > k:
                    count, seen = count + 1, set()
                seen.add(c)
            return count

        for _ in range(600):
            n, k = random.randint(1, 10), random.randint(1, 5)
            s = "".join(random.choices("abcde"[:random.randint(1, 5)], k=n))
            expected = max(partitions(s[:i] + c + s[i + 1:], k) for i in range(n) for c in "abcdefghijklmnopqrstuvwxyz")
            self.assertEqual(solve(s, k), expected)

    def test_full_alphabet(self):
        random = rng()
        letters = "abcdefghijklmnopqrstuvwxyz"

        def partitions(t, k):
            count, seen = 1, set()
            for c in t:
                if len(seen | {c}) > k:
                    count, seen = count + 1, set()
                seen.add(c)
            return count

        for _ in range(12):
            s = "".join(random.choices(letters, k=70))
            k = random.randint(1, 26)
            expected = max(partitions(s[:i] + c + s[i + 1:], k) for i in range(70) for c in letters)
            self.assertEqual(solve(s, k), expected)

    def test_large(self):
        random = rng()
        s = "".join(random.choices("abcdefghijklmnopqrstuvwxyz", k=10000))
        for k in (3, 25):
            _, seconds = timed(solve, s, k)
            self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
