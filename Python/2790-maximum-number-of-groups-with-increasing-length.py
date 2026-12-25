# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting, Math
class Solution:
    def maxIncreasingGroups(self, usageLimits: list[int]) -> int:
        groups = total = 0
        for limit in sorted(usageLimits):
            total += limit
            # Enough uses for sizes 1 .. groups + 1; each number adds at most one group.
            if total >= (groups + 1) * (groups + 2) // 2:
                groups += 1
        return groups
