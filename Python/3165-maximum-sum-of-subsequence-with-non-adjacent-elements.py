# Time: O((n + q) log n)
# Space: O(n)
# Topic: Segment Tree, Dynamic Programming
class Solution:
    def maximumSumSubsequence(self, nums: list[int], queries: list[list[int]]) -> int:
        leaves = 1 << (len(nums) - 1).bit_length()
        # free: both ends usable; skip_left / skip_right / skip_both: those ends must stay unused.
        free, skip_left, skip_right, skip_both = ([0] * (2 * leaves) for _ in range(4))
        free[leaves:leaves + len(nums)] = [value if value > 0 else 0 for value in nums]

        def join(v):
            a, b = 2 * v, 2 * v + 1
            # Of the two touching ends, at least one stays unused.
            x, y = free[a] + skip_left[b], skip_right[a] + free[b]
            free[v] = x if x > y else y
            x, y = skip_left[a] + skip_left[b], skip_both[a] + free[b]
            skip_left[v] = x if x > y else y
            x, y = free[a] + skip_both[b], skip_right[a] + skip_right[b]
            skip_right[v] = x if x > y else y
            x, y = skip_left[a] + skip_both[b], skip_both[a] + skip_right[b]
            skip_both[v] = x if x > y else y

        for v in range(leaves - 1, 0, -1):
            join(v)
        total = 0
        for position, value in queries:
            v = position + leaves
            value = max(value, 0)
            if free[v] != value:
                free[v] = value
                v >>= 1
                while v:
                    join(v)
                    v >>= 1
            total += free[1]
        return total % 1_000_000_007
