# Time: O(n (log n + log v)) for values up to v
# Space: O(n)
# Topic: Binary Search, Greedy, Number Theory
from math import gcd


class Solution:
    def minStable(self, nums: list[int], maxC: int) -> int:
        # longest[i]: length of the longest stable subarray that ends at i.
        longest, runs = [], []
        for i, x in enumerate(nums):
            # runs: distinct gcds of the subarrays ending here with their first starts.
            merged = []
            for common, start in runs + [(x, i)]:
                common = gcd(common, x)
                if common > 1 and (not merged or merged[-1][0] != common):
                    merged.append((common, start))
            runs = merged
            longest.append(i - runs[0][1] + 1 if runs else 0)

        def enough(limit):
            changes, last = 0, -1
            for i, length in enumerate(longest):
                # Changing the end of a run that is too long also breaks as many later ones as possible.
                if length > limit and i - last > limit:
                    changes += 1
                    last = i
            return changes <= maxC

        low, high = 0, max(longest)
        while low < high:
            middle = (low + high) // 2
            if enough(middle):
                high = middle
            else:
                low = middle + 1
        return low
