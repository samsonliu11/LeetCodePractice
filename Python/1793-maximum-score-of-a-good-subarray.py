# Time: O(n)
# Space: O(1)
# Topic: Two Pointers, Greedy
class Solution:
    def maximumScore(self, nums: list[int], k: int) -> int:
        left = right = k
        low = best = nums[k]
        while left > 0 or right < len(nums) - 1:
            before = nums[left - 1] if left > 0 else 0
            after = nums[right + 1] if right < len(nums) - 1 else 0
            # Taking the larger neighbor keeps the minimum as high as this length allows.
            if before > after:
                left -= 1
                low = min(low, before)
            else:
                right += 1
                low = min(low, after)
            best = max(best, low * (right - left + 1))
        return best
