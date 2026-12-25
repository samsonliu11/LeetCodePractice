import unittest

from helpers import load_solution, rng, timed

module = load_solution("3525-find-x-value-of-array-ii.py")
solve = module.Solution().resultArray


class FindXValueOfArrayIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([1, 2, 3, 4, 5], 3, [[2, 2, 0, 2], [3, 3, 3, 0], [0, 1, 0, 1]]), [2, 2, 2])
        self.assertEqual(solve([1, 2, 4, 8, 16, 32], 4, [[0, 2, 0, 2], [0, 2, 0, 1]]), [1, 0])
        self.assertEqual(solve([1, 1, 2, 1, 1], 2, [[2, 1, 0, 1]]), [5])

    def test_random(self):
        random = rng()
        for _ in range(1000):
            n, k = random.randint(1, 10), random.randint(1, 5)
            nums = [random.randint(1, 12) for _ in range(n)]
            now, queries, expected = nums[:], [], []
            for _ in range(8):
                index, value = random.randrange(n), random.randint(1, 12)
                start, x = random.randrange(n), random.randrange(k)
                now[index] = value
                product, found = 1, 0
                for y in now[start:]:
                    product *= y
                    found += product % k == x
                queries.append([index, value, start, x])
                expected.append(found)
            self.assertEqual(solve(nums, k, queries), expected)

    def test_large(self):
        n = 100000
        result, seconds = timed(solve, [1] * n, 5, [[i, 2 if i % 2 else 1, 0, 1] for i in range(20000)])
        self.assertEqual(result[0], n)
        self.assertLess(seconds, 5)


if __name__ == "__main__":
    unittest.main()
