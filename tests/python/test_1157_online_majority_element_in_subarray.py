import unittest
from collections import Counter

from helpers import load_solution, rng, timed

module = load_solution("1157-online-majority-element-in-subarray.py")


def brute(arr, left, right, threshold):
    value, count = Counter(arr[left:right + 1]).most_common(1)[0]
    return value if count >= threshold else -1


class OnlineMajorityElementInSubarrayTest(unittest.TestCase):
    def test_examples(self):
        checker = module.MajorityChecker([1, 1, 2, 2, 1, 1])
        self.assertEqual([checker.query(0, 5, 4), checker.query(0, 3, 3), checker.query(2, 3, 2)],
                         [1, -1, 2])

    def test_random(self):
        random = rng()
        for _ in range(400):
            top = random.choice((2, 3, 20000))
            arr = [random.randint(1, top) for _ in range(random.randint(1, 15))]
            checker = module.MajorityChecker(arr)
            for _ in range(20):
                left = random.randrange(len(arr))
                right = random.randrange(left, len(arr))
                size = right - left + 1
                threshold = random.randint(size // 2 + 1, size)
                self.assertEqual(checker.query(left, right, threshold),
                                 brute(arr, left, right, threshold))

    def test_large(self):
        random = rng()
        arr = [random.choice((20000, 20000, random.randint(1, 20000))) for _ in range(20000)]
        checker, seconds = timed(module.MajorityChecker, arr)
        self.assertLess(seconds, 1)
        found, seconds = timed(lambda: [checker.query(i, 19999 - i, (20000 - 2 * i) // 2 + 1)
                                        for i in range(9000)])
        self.assertEqual(set(found), {20000})
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
