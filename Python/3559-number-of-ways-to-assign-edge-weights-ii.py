# Time: O(n log n + q)
# Space: O(n log n)
# Topic: Tree, Lowest Common Ancestor, Combinatorics, Sparse Table
class Solution:
    def assignEdgeWeights(self, edges: list[list[int]], queries: list[list[int]]) -> list[int]:
        n = len(edges) + 1
        graph = [[] for _ in range(n + 1)]
        for u, v in edges:
            graph[u].append(v)
            graph[v].append(u)
        # row[i]: depth of the parent of the i-th node in preorder.
        place, depth, row = [-1] * (n + 1), [0] * (n + 1), []
        stack = [1]
        while stack:
            v = stack.pop()
            place[v] = len(row)
            row.append(depth[v] - 1)
            for child in graph[v]:
                if place[child] < 0:
                    depth[child] = depth[v] + 1
                    stack.append(child)
        table, span = [row], 1
        while 2 * span <= n:
            row = list(map(min, row, row[span:]))
            table.append(row)
            span *= 2
        ways = [0, 1]
        for _ in range(n):
            ways.append(ways[-1] * 2 % 1_000_000_007)
        answer = []
        for u, v in queries:
            low, high = place[u], place[v]
            if low == high:
                answer.append(0)
                continue
            if low > high:
                low, high = high, low
            # The shallowest parent among the later nodes is the common ancestor.
            level = (high - low).bit_length() - 1
            top = min(table[level][low + 1], table[level][high - (1 << level) + 1])
            answer.append(ways[depth[u] + depth[v] - 2 * top])
        return answer
