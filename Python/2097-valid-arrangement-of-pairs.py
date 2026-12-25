# Time: O(n)
# Space: O(n)
# Topic: Graph, Eulerian Path
from collections import defaultdict


class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        graph, balance = defaultdict(list), defaultdict(int)
        for start, end in pairs:
            graph[start].append(end)
            balance[start] += 1
            balance[end] -= 1
        # An open trail starts at the vertex with one surplus exit; a circuit starts anywhere.
        origin = next((v for v, surplus in balance.items() if surplus == 1), pairs[0][0])

        trail, stack = [], [origin]
        while stack:
            exits = graph[stack[-1]]
            if exits:
                stack.append(exits.pop())
            else:
                trail.append(stack.pop())
        trail.reverse()
        return [[a, b] for a, b in zip(trail, trail[1:])]
