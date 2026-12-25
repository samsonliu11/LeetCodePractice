# Time: O(n log s) for the total sum s
# Space: O(n)
# Topic: Dynamic Programming, Convex Hull Trick, Binary Search, Greedy
from collections import deque
from itertools import accumulate


class Solution:
    def minPartitionScore(self, nums: list[int], k: int) -> int:
        sums = [0, *accumulate(nums)]
        n, total = len(nums), sums[-1]
        # Costs are scaled by scale and each part adds one, so ties prefer fewer parts.
        scale = n + 1

        def solve(fee):
            # best(i) = min over j of best(j) + (sums[i] - sums[j])^2 + fee; each j is a line in sums[i].
            charge = fee * scale + 1
            lines = deque([(0, 0)])
            for x in sums[1:]:
                while len(lines) > 1 and lines[1][0] * x + lines[1][1] <= lines[0][0] * x + lines[0][1]:
                    lines.popleft()
                slope, offset = lines[0]
                best = slope * x + offset + scale * x * x + charge
                slope, offset = -2 * scale * x, best + scale * x * x
                while len(lines) > 1:
                    (a, b), (c, d) = lines[-2], lines[-1]
                    # The last line is never lowest between its neighbors.
                    if (offset - b) * (a - c) > (d - b) * (a - slope):
                        break
                    lines.pop()
                lines.append((slope, offset))
            return divmod(best, scale)

        low, high = 0, total * total
        while low < high:
            fee = (low + high) // 2
            if solve(fee)[1] <= k:
                high = fee
            else:
                low = fee + 1
        squares = solve(low)[0] - low * k
        return (squares + total) // 2
