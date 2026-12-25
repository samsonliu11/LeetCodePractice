# Time: O(n + q * n / w) for q queries and word size w
# Space: O(n)
# Topic: Bit Manipulation, Bitmask, Simulation
from typing import List


class Solution:
    def handleQuery(
        self, nums1: List[int], nums2: List[int], queries: List[List[int]]
    ) -> List[int]:
        # Only the number of ones matters, so nums1 lives in one integer, bit i for index i.
        ones = int("".join(map(str, reversed(nums1))), 2)
        total, count = sum(nums2), sum(nums1)
        answers = []
        for kind, a, b in queries:
            if kind == 1:
                ones ^= (1 << b + 1) - (1 << a)
                count = -1
            elif kind == 2:
                if count < 0:
                    count = ones.bit_count()
                total += count * a
            else:
                answers.append(total)
        return answers
