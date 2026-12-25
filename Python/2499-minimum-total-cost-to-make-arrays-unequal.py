# Time: O(n)
# Space: O(n)
# Topic: Greedy, Hash Table, Counting
from collections import Counter


class Solution:
    def minimumTotalCost(self, nums1: list[int], nums2: list[int]) -> int:
        clashes = [i for i, (a, b) in enumerate(zip(nums1, nums2)) if a == b]
        if not clashes:
            return 0
        value, count = Counter(nums1[i] for i in clashes).most_common(1)[0]
        cost = sum(clashes)
        # Copies of a majority value that the other clashes cannot absorb.
        excess = 2 * count - len(clashes)
        for i, (a, b) in enumerate(zip(nums1, nums2)):
            if excess <= 0:
                break
            if a != b and a != value and b != value:
                cost += i
                excess -= 1
        return cost if excess <= 0 else -1
