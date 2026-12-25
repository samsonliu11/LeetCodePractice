# Time: O(n + q)
# Space: O(n)
# Topic: Prefix Sum, Arrays, Range Query
class Solution:
    def countStableSubarrays(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        n = len(nums)
        # stop[i]: end of the non-decreasing run that holds i.
        stop = [n] * n
        for i in range(n - 2, -1, -1):
            stop[i] = stop[i + 1] if nums[i] <= nums[i + 1] else i + 1
        # stable[i]: stable subarrays that end before i, wherever they start.
        stable, start = [0], 0
        for i in range(n):
            if i == stop[start]:
                start = i
            stable.append(stable[-1] + i - start + 1)
        answer = []
        for l, r in queries:
            # Ends in the run of l reach back to l only; all later runs begin inside the range.
            split = min(stop[l], r + 1)
            size = split - l
            answer.append(size * (size + 1) // 2 + stable[r + 1] - stable[split])
        return answer
