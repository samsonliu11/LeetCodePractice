# Time: O(k * 3^k) for k slots
# Space: O(3^k)
# Topic: Dynamic Programming, Bitmask
class Solution:
    def maximumANDSum(self, nums: list[int], numSlots: int) -> int:
        # Base-3 digit s holds how many numbers slot s + 1 has; the digit sum is the
        # index of the next number to place, so numbers enter in a fixed order.
        powers = [3**slot for slot in range(numSlots)]
        best = [-1] * 3**numSlots
        best[0] = 0
        for state, total in enumerate(best):
            if total < 0:
                continue
            fill = [state // power % 3 for power in powers]
            placed = sum(fill)
            if placed == len(nums):
                continue
            for slot, power in enumerate(powers):
                if fill[slot] < 2:
                    gain = total + (nums[placed] & (slot + 1))
                    if gain > best[state + power]:
                        best[state + power] = gain
        return max(best)
