import unittest
from collections import Counter

from helpers import load_solution, rng, timed

MajorityChecker = load_solution("1157-online-majority-element-in-subarray.py").MajorityChecker


def brute(arr, left, right, threshold):
    value, freq = Counter(arr[left : right + 1]).most_common(1)[0]
    return value if freq >= threshold else -1


class TestMajorityChecker(unittest.TestCase):
    def test_examples(self):
        checker = MajorityChecker([1, 1, 2, 2, 1, 1])
        self.assertEqual(checker.query(0, 5, 4), 1)
        self.assertEqual(checker.query(0, 3, 3), -1)
        self.assertEqual(checker.query(2, 3, 2), 2)

    def test_edge_cases(self):
        checker = MajorityChecker([7])
        self.assertEqual(checker.query(0, 0, 1), 7)
        checker = MajorityChecker([1, 2, 1, 2, 1])
        self.assertEqual(checker.query(0, 4, 3), 1)
        self.assertEqual(checker.query(1, 3, 2), 2)
        self.assertEqual(checker.query(0, 3, 3), -1)
        self.assertEqual(checker.query(4, 4, 1), 1)

    def test_random_against_brute(self):
        r = rng(1157)
        for _ in range(300):
            arr = [r.randint(1, r.choice((2, 3, 6))) for _ in range(r.randint(1, 40))]
            checker = MajorityChecker(arr)
            for _ in range(30):
                left = r.randint(0, len(arr) - 1)
                right = r.randint(left, len(arr) - 1)
                length = right - left + 1
                threshold = r.randint(length // 2 + 1, length)
                self.assertEqual(checker.query(left, right, threshold), brute(arr, left, right, threshold))

    def test_max_constraints(self):
        r = rng(1)
        n = 20000
        arr = [1 if r.random() < 0.55 else r.randint(1, 20000) for _ in range(n)]
        queries = []
        for _ in range(10000):
            left = r.randint(0, 2000)
            right = r.randint(n - 2000, n - 1)
            queries.append((left, right, (right - left + 1) // 2 + 1))

        def workload():
            checker = MajorityChecker(arr)
            return [checker.query(*q) for q in queries]

        out, seconds = timed(workload)
        self.assertEqual(out[0], brute(arr, *queries[0]))
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
