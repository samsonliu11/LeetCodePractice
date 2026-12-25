# Time: O(n * k)
# Space: O(n * k)
# Topic: Dynamic Programming, Hash Table
class Solution:
    def maximumLength(self, nums: list[int], k: int) -> int:
        n = len(nums)
        # before[i]: longest choice among the first i numbers with one change fewer.
        before = [0] * n
        for _ in range(k + 1):
            ending, best, now = {}, 0, []
            for x, changed in zip(nums, before):
                now.append(best)
                length = ending.get(x, 0)
                # Extend a choice ending in x, or change over to x.
                ending[x] = length = (length if length > changed else changed) + 1
                if length > best:
                    best = length
            before = now
        return best
