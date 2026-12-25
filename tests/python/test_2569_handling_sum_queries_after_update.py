import unittest

from helpers import load_solution, rng, timed

module = load_solution("2569-handling-sum-queries-after-update.py")
solve = module.Solution().handleQuery


def brute(nums1, nums2, queries):
    nums1, nums2, answers = nums1[:], nums2[:], []
    for kind, a, b in queries:
        if kind == 1:
            for i in range(a, b + 1):
                nums1[i] ^= 1
        elif kind == 2:
            nums2 = [y + x * a for x, y in zip(nums1, nums2)]
        else:
            answers.append(sum(nums2))
    return answers


def random_queries(random, n, size, top):
    queries = []
    for _ in range(size):
        left, right = sorted((random.randrange(n), random.randrange(n)))
        queries.append(random.choice(([1, left, right], [2, random.randint(0, top), 0], [3, 0, 0])))
    return queries


class HandlingSumQueriesAfterUpdateTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 0, 1], [0, 0, 0], [[1, 1, 1], [2, 1, 0], [3, 0, 0]]), [3])
        self.assertEqual(solve([1], [5], [[2, 0, 0], [3, 0, 0]]), [5])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(1, 12)
            nums1 = [random.randint(0, 1) for _ in range(n)]
            nums2 = [random.randint(0, 9) for _ in range(n)]
            queries = random_queries(random, n, 15, 5)
            self.assertEqual(solve(nums1, nums2, queries), brute(nums1, nums2, queries))

    def test_large(self):
        n = 10**5
        queries = [[1, 0, n - 1], [2, 10**6, 0]] * (n // 2 - 1) + [[3, 0, 0]]
        result, seconds = timed(solve, [1] * n, [10**9] * n, queries)
        self.assertEqual(result, [n * 10**9 + (n // 2 - 1) // 2 * n * 10**6])
        self.assertLess(seconds, 6)


if __name__ == "__main__":
    unittest.main()
