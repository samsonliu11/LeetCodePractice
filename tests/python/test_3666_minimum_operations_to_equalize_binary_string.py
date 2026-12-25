import unittest

from helpers import load_solution

module = load_solution("3666-minimum-operations-to-equalize-binary-string.py")
solve = module.Solution().minOperations


class MinimumOperationsToEqualizeBinaryStringTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('110', 1), 1)
        self.assertEqual(solve('0101', 3), 2)
        self.assertEqual(solve('101', 2), -1)

    def test_all_small(self):
        for n in range(1, 13):
            for k in range(1, n + 1):
                steps, layer = {0: 0}, [0]
                for zeros in layer:
                    for hit in range(max(0, k - n + zeros), min(k, zeros) + 1):
                        after = zeros - hit + k - hit
                        if after not in steps:
                            steps[after] = steps[zeros] + 1
                            layer.append(after)
                for zeros in range(n + 1):
                    self.assertEqual(solve("0" * zeros + "1" * (n - zeros), k), steps.get(zeros, -1))

    def test_large(self):
        self.assertEqual(solve("0" * 100000, 1), 100000)
        self.assertEqual(solve("01" * 50000, 99999), 50000)


if __name__ == "__main__":
    unittest.main()
