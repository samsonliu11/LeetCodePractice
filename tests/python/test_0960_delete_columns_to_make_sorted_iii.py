import unittest

from helpers import load_solution, rng, timed

module = load_solution("0960-delete-columns-to-make-sorted-iii.py")
solve = module.Solution().minDeletionSize


def brute(strs):
    width = len(strs[0])
    best = width
    for mask in range(1, 1 << width):
        rows = [[c for i, c in enumerate(row) if mask >> i & 1] for row in strs]
        if all(row == sorted(row) for row in rows):
            best = min(best, width - len(rows[0]))
    return best


class DeleteColumnsToMakeSortedIiiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(['babca', 'bbazb']), 3)
        self.assertEqual(solve(['edcba']), 4)
        self.assertEqual(solve(['ghi', 'def', 'abc']), 0)

    def test_random(self):
        random = rng()
        for _ in range(500):
            width = random.randint(1, 7)
            strs = ["".join(random.choices("abcd", k=width)) for _ in range(random.randint(1, 3))]
            self.assertEqual(solve(strs), brute(strs), strs)

    def test_large(self):
        result, seconds = timed(solve, ["a" * 100] * 100)
        self.assertEqual(result, 0)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
