# Time: O(n)
# Space: O(n)
# Topic: Tree, Dynamic Programming
class Solution:
    def sumOfDistancesInTree(self, n: int, edges: list[list[int]]) -> list[int]:
        graph = [[] for _ in range(n)]
        for a, b in edges:
            graph[a].append(b)
            graph[b].append(a)
        parent = [-1] * n
        depth = [0] * n
        order = [0]
        for node in order:
            for child in graph[node]:
                if child != parent[node]:
                    parent[child] = node
                    depth[child] = depth[node] + 1
                    order.append(child)
        size = [1] * n
        for node in reversed(order[1:]):
            size[parent[node]] += size[node]
        totals = [0] * n
        totals[0] = sum(depth)
        for node in order[1:]:
            # Moving into a subtree approaches its nodes by one and leaves the others by one.
            totals[node] = totals[parent[node]] + n - 2 * size[node]
        return totals
