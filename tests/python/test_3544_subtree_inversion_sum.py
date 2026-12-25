import unittest

from helpers import load_solution, rng, timed

module = load_solution("3544-subtree-inversion-sum.py")
solve = module.Solution().subtreeInversionSum


class SubtreeInversionSumTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [2, 6]], [4, -8, -6, 3, 7, -2, 5], 2), 27)
        self.assertEqual(solve([[0, 1], [1, 2], [2, 3], [3, 4]], [-1, 3, -2, 4, -5], 2), 9)
        self.assertEqual(solve([[0, 1], [0, 2]], [0, -1, -2], 3), 3)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n, k = random.randint(2, 9), random.randint(1, 5)
            nums = [random.randint(-9, 9) for _ in range(n)]
            parent = [random.randint(max(0, v - 2), v - 1) if v else -1 for v in range(n)]
            best = -(10**9)
            for mask in range(1 << n):
                # gap[v]: distance to the closest inverted node at or above v.
                sign, gap, total = [0] * n, [99] * n, 0
                for v in range(n):
                    sign[v] = sign[parent[v]] if v else 1
                    gap[v] = gap[parent[v]] + 1 if v else 99
                    if mask >> v & 1:
                        if gap[v] < k:
                            break
                        sign[v], gap[v] = -sign[v], 0
                    total += sign[v] * nums[v]
                else:
                    best = max(best, total)
            edges = [[v, parent[v]] for v in range(1, n)]
            random.shuffle(edges)
            self.assertEqual(solve(edges, nums, k), best, (edges, nums, k))

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, [[v, v + 1] for v in range(n - 1)], [-50000] * n, 50)
        self.assertEqual(result, 50000 * n)
        self.assertLess(seconds, 1)


if __name__ == "__main__":
    unittest.main()
