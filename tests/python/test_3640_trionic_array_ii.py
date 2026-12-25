import re
import unittest

from helpers import load_solution, rng

module = load_solution("3640-trionic-array-ii.py")
solve = module.Solution().maxSumTrionic


class TrionicArrayIiTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([0, -2, -1, -3, 0, 2, -1]), -4)
        self.assertEqual(solve([1, 4, 2, 7]), 14)

    def test_random(self):
        random = rng()
        for _ in range(1500):
            nums = [random.randint(-6, 6) for _ in range(random.randint(4, 10))]
            steps = "".join("+" if b > a else "-" if b < a else "0" for a, b in zip(nums, nums[1:]))
            sums = [sum(nums[l:r + 1]) for l in range(len(nums)) for r in range(l + 3, len(nums))
                    if re.fullmatch(r"\++-+\++", steps[l:r])]
            if sums:
                self.assertEqual(solve(nums), max(sums))


if __name__ == "__main__":
    unittest.main()
