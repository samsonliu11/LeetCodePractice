# Time: O(n)
# Space: O(1)
# Topic: Dynamic Programming, Arrays
class Solution:
    def maxSumTrionic(self, nums: list[int]) -> int:
        lowest = float("-inf")
        # Best sums ending here inside the first rise, the fall, and the last rise.
        rise = fall = again = best = lowest
        for last, x in zip(nums, nums[1:]):
            if x > last:
                rise, fall, again = max(rise, last) + x, lowest, max(again, fall) + x
            elif x < last:
                rise, fall, again = lowest, max(fall, rise) + x, lowest
            else:
                rise = fall = again = lowest
            best = max(best, again)
        return best
