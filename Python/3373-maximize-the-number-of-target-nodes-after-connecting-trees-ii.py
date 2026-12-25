# Time: O(n + m)
# Space: O(n + m)
# Topic: Tree, Breadth-First Search, Graph, Counting
class Solution:
    def maxTargetNodes(self, edges1: list[list[int]], edges2: list[list[int]]) -> list[int]:
        def colours(edges):
            graph = [[] for _ in range(len(edges) + 1)]
            for a, b in edges:
                graph[a].append(b)
                graph[b].append(a)
            colour, order = [-1] * len(graph), [0]
            colour[0] = 0
            for u in order:
                for v in graph[u]:
                    if colour[v] < 0:
                        colour[v] = 1 - colour[u]
                        order.append(v)
            return colour

        first, second = colours(edges1), colours(edges2)
        # The new edge can always lead to the larger class of the second tree.
        gained = max(second.count(0), second.count(1))
        near = first.count(0), first.count(1)
        return [near[c] + gained for c in first]
