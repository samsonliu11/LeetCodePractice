# Time: O(n)
# Space: O(n)
# Topic: Prefix Sum, Hash Table, Counting
from collections import Counter
from itertools import accumulate


class Solution:
    def waysToPartition(self, nums: list[int], k: int) -> int:
        prefixes = list(accumulate(nums))
        total = prefixes.pop()
        # Prefix sums at the cuts before and after the changed element.
        before, after = Counter(), Counter(prefixes)
        best = after[total / 2]
        for x, prefix in zip(nums, prefixes + [None]):
            change = k - x
            best = max(best, before[(total + change) / 2] + after[(total - change) / 2])
            after[prefix] -= 1
            before[prefix] += 1
        return best
