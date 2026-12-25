import unittest

from helpers import load_solution, rng, timed

module = load_solution("4017-peaks-in-array-ii.py")
solve = module.Solution().countOfPeaks


class PeaksInArrayIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 3, 2, 4], [[1, 0, 3], [2, 1, 1], [1, 0, 3]]), [2, 0])
        self.assertEqual(solve([9, 8, 9, 8], [[1, 1, 3], [2, 2, 1], [1, 0, 2]]), [1, 0])
        self.assertEqual(solve([3, 6, 2, 7, 1], [[1, 1, 3], [2, 3, 0], [1, 0, 4]]), [0, 3])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n = random.randint(3, 10)
            nums = [random.randint(0, 5) for _ in range(n)]
            now, queries, expected = nums[:], [], []
            for _ in range(12):
                if random.random() < 0.5:
                    index, value = random.randrange(n), random.randint(0, 5)
                    now[index] = value
                    queries.append([2, index, value])
                    continue
                left, right = sorted(random.sample(range(n), 2))
                queries.append([1, left, right])
                expected.append(sum(any(now[k - 1] < now[k] > now[k + 1] for k in range(i + 1, j))
                                    for i in range(left, right + 1) for j in range(i + 2, right + 1)))
            self.assertEqual(solve(nums, queries), expected)

    def test_large(self):
        n = 100000
        queries = [[1, 0, n - 1] if i % 2 else [2, i, 5] for i in range(n)]
        _, seconds = timed(solve, [i % 2 for i in range(n)], queries)
        self.assertLess(seconds, 4)


if __name__ == "__main__":
    unittest.main()
