# Time: O(n log n + n log v) for values up to v
# Space: O(n)
# Topic: Bit Manipulation, Hash Table, Greedy, Sorting
class Solution:
    def maximumStrongPairXor(self, nums: list[int]) -> int:
        nums = sorted(set(nums))
        best = 0
        for bit in range(nums[-1].bit_length() - 1, -1, -1):
            wanted = best >> bit | 1
            # largest[p]: largest number so far whose bits from this one up are p.
            largest = {}
            for y in nums:
                prefix = y >> bit
                largest[prefix] = y
                # Among the smaller numbers the largest one is the closest to y.
                if 2 * largest.get(prefix ^ wanted, 0) >= y:
                    best |= 1 << bit
                    break
        return best
