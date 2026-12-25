import unittest

from helpers import load_solution, rng, timed

module = load_solution("3624-number-of-integers-with-popcount-depth-equal-to-k-ii.py")
solve = module.Solution().popcountDepth


class NumberOfIntegersWithPopcountDepthEqualToKIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([2, 4], [[1, 0, 1, 1], [2, 1, 1], [1, 0, 1, 0]]), [2, 1])
        self.assertEqual(solve([3, 5, 6], [[1, 0, 2, 2], [2, 1, 4], [1, 1, 2, 1], [1, 0, 1, 0]]), [3, 1, 0])
        self.assertEqual(solve([1, 2], [[1, 0, 1, 1], [2, 0, 3], [1, 0, 0, 1], [1, 0, 0, 2]]), [1, 0, 1])

    def test_random(self):
        def depth(x):
            return 0 if x == 1 else 1 + depth(bin(x).count("1"))

        random = rng()
        for _ in range(500):
            n = random.randint(1, 10)
            pool = [1, 2, 3, 7, 2**23 - 1, 2**49 - 1, 10**15, 5, 6, 64]
            nums = random.choices(pool, k=n)
            now, queries, expected = nums[:], [], []
            for _ in range(15):
                if random.random() < 0.4:
                    index, value = random.randrange(n), random.choice(pool)
                    now[index] = value
                    queries.append([2, index, value])
                else:
                    left, right = sorted((random.randrange(n), random.randrange(n)))
                    k = random.randint(0, 5)
                    queries.append([1, left, right, k])
                    expected.append(sum(depth(x) == k for x in now[left:right + 1]))
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        n = 100000
        queries = [[2, i, i + 1] if i % 2 else [1, 0, n - 1, 1] for i in range(n)]
        _, seconds = timed(solve, [10**15] * n, queries)
        self.assertLess(seconds, 3)


if __name__ == "__main__":
    unittest.main()
