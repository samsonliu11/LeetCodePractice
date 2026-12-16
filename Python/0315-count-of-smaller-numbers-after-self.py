# Time: O(n * log(n))
# Space: O(n)
# Topic: Fenwick Tree


class Solution:
    def countSmaller(self, nums: list[int]) -> list[int]:
        rank = {value: i for i, value in enumerate(sorted(set(nums)), 1)}
        size = len(rank)
        tree = [0] * (size + 1)
        result = [0] * len(nums)
        # Scanning right to left keeps exactly nums[i + 1:] in the tree.
        for i in range(len(nums) - 1, -1, -1):
            r = rank[nums[i]]
            count, j = 0, r - 1
            while j > 0:
                count += tree[j]
                j -= j & -j
            result[i] = count
            j = r
            while j <= size:
                tree[j] += 1
                j += j & -j
        return result
