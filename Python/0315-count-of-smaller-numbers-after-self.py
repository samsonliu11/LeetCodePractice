# Time: O(n log n)
# Space: O(n)
# Topic: Fenwick Tree, Coordinate Compression
class Solution:
    def countSmaller(self, nums: list[int]) -> list[int]:
        rank = {value: i for i, value in enumerate(sorted(set(nums)), 1)}
        tree = [0] * (len(rank) + 1)
        counts = [0] * len(nums)
        for i in range(len(nums) - 1, -1, -1):
            position = rank[nums[i]]
            node = position - 1
            smaller = 0
            while node:
                smaller += tree[node]
                node &= node - 1
            counts[i] = smaller
            while position < len(tree):
                tree[position] += 1
                position += position & -position
        return counts
