# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming, Depth-First Search
class Solution:
    def subtreeInversionSum(self, edges: list[list[int]], nums: list[int], k: int) -> int:
        n = len(nums)
        graph = [[] for _ in range(n)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)
        # far[v]: ancestor k levels above v, or n when there is none.
        parent, far, order, path = [n] * n, [n] * n, [], []
        stack = [(0, 0)]
        while stack:
            v, depth = stack.pop()
            del path[depth:]
            path.append(v)
            order.append(v)
            if depth >= k:
                far[v] = path[depth - k]
            for child in graph[v]:
                if child != parent[v]:
                    parent[child] = v
                    stack.append((child, depth + 1))
        # high/low: extreme subtree sums when v itself may be inverted.
        # total: plain subtree sum. The deep_* lists sum over descendants exactly k levels below.
        high, low, total = nums + [0], nums + [0], nums + [0]
        deep_high, deep_low, deep_total = [0] * (n + 1), [0] * (n + 1), [0] * (n + 1)
        for v in reversed(order):
            # Inverting v negates the next k - 1 levels as well; deeper nodes are free again.
            near = total[v] - deep_total[v]
            top = max(high[v], -near - deep_low[v])
            bottom = min(low[v], -near - deep_high[v])
            up, above = parent[v], far[v]
            high[up] += top
            low[up] += bottom
            total[up] += total[v]
            deep_high[above] += top
            deep_low[above] += bottom
            deep_total[above] += total[v]
        return high[n]
