# Time: O(n * S / w) for total S and word size w
# Space: O(S / w)
# Topic: Dynamic Programming, Bitset
class Solution:
    def canPartition(self, nums: list[int]) -> bool:
        half, odd = divmod(sum(nums), 2)
        if odd:
            return False
        # Bit s is set when some subset sums to s; sums above half are dropped.
        limit = (1 << (half + 1)) - 1
        reachable = 1
        for num in nums:
            reachable |= reachable << num & limit
        return bool(reachable >> half & 1)
