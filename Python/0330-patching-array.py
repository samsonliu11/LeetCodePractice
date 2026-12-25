# Time: O(m + log n) for m given numbers
# Space: O(1)
# Topic: Greedy, Array
class Solution:
    def minPatches(self, nums: list[int], n: int) -> int:
        patches = used = 0
        # Every value below `reach` can be formed.
        reach = 1
        while reach <= n:
            if used < len(nums) and nums[used] <= reach:
                reach += nums[used]
                used += 1
            else:
                # Something at most `reach` has to be added, and `reach` itself extends furthest.
                reach *= 2
                patches += 1
        return patches
