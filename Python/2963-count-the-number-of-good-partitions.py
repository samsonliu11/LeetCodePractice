# Time: O(n)
# Space: O(n)
# Topic: Hash Table, Intervals, Combinatorics
class Solution:
    def numberOfGoodPartitions(self, nums: list[int]) -> int:
        last = {x: i for i, x in enumerate(nums)}
        ways, reach = 1, 0
        for i, x in enumerate(nums):
            # A cut before i is possible once every earlier number has ended.
            if i > reach:
                ways = ways * 2 % 1_000_000_007
            reach = max(reach, last[x])
        return ways
