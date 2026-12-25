# Time: O(n log n log v) for values up to v
# Space: O(n)
# Topic: Greedy, Bit Manipulation, Sorting
class Solution:
    def maximumAND(self, nums: list[int], k: int, m: int) -> int:
        best = 0
        for bit in range(30, -1, -1):
            goal = best | 1 << bit
            costs = []
            for x in nums:
                # From the highest missing bit down, x turns into the goal; above it stays as it is.
                changed = (1 << (goal & ~x).bit_length()) - 1
                costs.append((goal & changed) - (x & changed))
            costs.sort()
            if sum(costs[:m]) <= k:
                best = goal
        return best
