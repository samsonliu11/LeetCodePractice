# Time: O(n log v) for values up to v
# Space: O(log v)
# Topic: Bit Manipulation, Dynamic Programming
class Solution:
    def minimumDifference(self, nums: list[int], k: int) -> int:
        best = float("inf")
        # Distinct ORs of the subarrays ending here; each one more adds a bit, so there are few.
        ors = set()
        for x in nums:
            ors = {value | x for value in ors}
            ors.add(x)
            best = min(best, min(abs(k - value) for value in ors))
        return best
