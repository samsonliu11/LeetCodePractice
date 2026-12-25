# Time: O(n + s log s) for the total value s
# Space: O(n + s)
# Topic: Tree, Number Theory, Counting, Depth-First Search
from collections import Counter


class Solution:
    def componentValue(self, nums: list[int], edges: list[list[int]]) -> int:
        n = len(nums)
        near = [[] for _ in range(n)]
        for a, b in edges:
            near[a].append(b)
            near[b].append(a)
        order, parent = [0], [-1] * n
        for u in order:
            for v in near[u]:
                if v != parent[u]:
                    parent[v] = u
                    order.append(v)
        sums = nums[:]
        for v in reversed(order[1:]):
            sums[parent[v]] += sums[v]
        count, total = Counter(sums), sums[0]
        for parts in range(min(n, total // max(nums)), 0, -1):
            if total % parts == 0:
                # Each component is cut off at a subtree whose sum is a multiple of the common value.
                value = total // parts
                if sum(count[multiple] for multiple in range(value, total + 1, value)) == parts:
                    return parts - 1
        return 0
