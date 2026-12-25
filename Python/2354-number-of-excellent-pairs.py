# Time: O(n)
# Space: O(n)
# Topic: Bit Manipulation, Counting, Prefix Sum
class Solution:
    def countExcellentPairs(self, nums: list[int], k: int) -> int:
        # OR and AND together hold exactly the set bits of both numbers.
        count = [0] * 31
        for x in set(nums):
            count[x.bit_count()] += 1
        return sum(a * sum(count[max(0, k - bits):]) for bits, a in enumerate(count))
