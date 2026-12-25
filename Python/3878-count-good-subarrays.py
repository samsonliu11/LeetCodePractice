# Time: O(n log v) for values up to v
# Space: O(n)
# Topic: Bit Manipulation, Hash Table, Dynamic Programming
class Solution:
    def countGoodSubarrays(self, nums: list[int]) -> int:
        # Runs of starts with equal OR, nearest first: value and last start of the run.
        runs, latest = [], {}
        total = 0
        for i, x in enumerate(nums):
            latest[x] = i
            merged = [(x, i)]
            for value, stop in runs:
                value |= x
                if value != merged[-1][0]:
                    merged.append((value, stop))
            runs = merged
            for (value, stop), below in zip(runs, [stop for _, stop in runs[1:]] + [-1]):
                # The OR must occur itself, at or after the start.
                total += max(min(stop, latest.get(value, -1)) - below, 0)
        return total
