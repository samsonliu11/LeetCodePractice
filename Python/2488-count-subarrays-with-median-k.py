# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Hash Table, Median
from collections import Counter


class Solution:
    def countSubarrays(self, nums: list[int], k: int) -> int:
        middle = nums.index(k)
        # Balances (larger minus smaller numbers) of the stretches that end at k.
        balance, left = 0, Counter({0: 1})
        for x in reversed(nums[:middle]):
            balance += 1 if x > k else -1
            left[balance] += 1
        # Together with a stretch to the right the balance must be 0, or 1 for even length.
        balance, total = 0, left[0] + left[1]
        for x in nums[middle + 1:]:
            balance += 1 if x > k else -1
            total += left[-balance] + left[1 - balance]
        return total
