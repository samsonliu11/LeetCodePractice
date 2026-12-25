# Time: O(n)
# Space: O(v) for v distinct values
# Topic: Combinatorics, Counting, Hash Table
from collections import Counter
from math import comb


class Solution:
    def subsequencesWithMiddleMode(self, nums: list[int]) -> int:
        n = len(nums)
        left, right = Counter(), Counter(nums)
        # Sums over all values except the middle one, for L copies before it and R after it.
        lr = lrr = llr = left_pairs = 0
        right_pairs = sum(comb(c, 2) for c in right.values())
        total = 0
        for i, x in enumerate(nums):
            a, b = left[x], right[x]
            lr -= a * b
            lrr -= a * b * b
            llr -= a * a * b
            left_pairs -= comb(a, 2)
            right_pairs -= comb(b, 2)
            b -= 1
            p, q = i - a, n - 1 - i - b
            # Two or more further copies always win.
            for s in range(3):
                for t in range(2 - s, 3):
                    total += comb(a, s) * comb(p, 2 - s) * comb(b, t) * comb(q, 2 - t)
            # One further copy wins only if the other three values all differ.
            total += a * (p * (comb(q, 2) - right_pairs) - q * lr + lrr)
            total += b * (q * (comb(p, 2) - left_pairs) - p * lr + llr)
            a += 1
            left[x], right[x] = a, b
            lr += a * b
            lrr += a * b * b
            llr += a * a * b
            left_pairs += comb(a, 2)
            right_pairs += comb(b, 2)
        return total % 1_000_000_007
