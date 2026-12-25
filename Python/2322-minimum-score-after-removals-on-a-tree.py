# Time: O(n^2)
# Space: O(n)
# Topic: Tree, Depth-First Search, Bit Manipulation
class Solution:
    def minimumScore(self, nums: list[int], edges: list[list[int]]) -> int:
        n = len(nums)
        neighbors = [[] for _ in range(n)]
        for a, b in edges:
            neighbors[a].append(b)
            neighbors[b].append(a)

        # In preorder, each subtree occupies the contiguous range [i, end[i]).
        parent, order, stack = [-1] * n, [], [0]
        while stack:
            node = stack.pop()
            order.append(node)
            for child in neighbors[node]:
                if child != parent[node]:
                    parent[child] = node
                    stack.append(child)
        position = {node: i for i, node in enumerate(order)}
        end = list(range(1, n + 1))
        xors = [nums[node] for node in order]
        for i in range(n - 1, 0, -1):
            up = position[parent[order[i]]]
            xors[up] ^= xors[i]
            end[up] = max(end[up], end[i])

        # Cut the edges above positions i < j; the second subtree is inside or beside the first.
        total, best = xors[0], float('inf')
        for i in range(1, n):
            first, rest = xors[i], total ^ xors[i]
            for second in xors[i + 1:end[i]]:
                parts = rest, first ^ second, second
                best = min(best, max(parts) - min(parts))
            for second in xors[end[i]:]:
                parts = first, second, rest ^ second
                best = min(best, max(parts) - min(parts))
        return best
