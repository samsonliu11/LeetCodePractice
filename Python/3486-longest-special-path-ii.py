# Time: O(n)
# Space: O(n + v) for values up to v
# Topic: Tree, Depth-First Search, Hash Table, Sliding Window
class Solution:
    def longestSpecialPath(self, edges: list[list[int]], nums: list[int]) -> list[int]:
        graph = [[] for _ in nums]
        for u, v, w in edges:
            graph[u].append((v, w))
            graph[v].append((u, w))
        # last[value]: 1 + depth of its latest node on the current root path.
        last = [0] * (max(nums) + 1)
        path = []
        longest, nodes = 0, 1
        # first >= second are the two largest "last" values met by the nodes of the path.
        stack = [(0, -1, 0, 0, 0, 0)]
        while stack:
            v, parent, depth, length, first, second = stack.pop()
            if v < 0:
                last[nums[~v]] = parent
                continue
            previous = last[nums[v]]
            if previous > first:
                first, second = previous, first
            elif previous > second:
                second = previous
            del path[depth:]
            path.append(length)
            # Starting at depth second leaves at most one repeated value.
            span, count = length - path[second], depth - second + 1
            if span > longest or span == longest and count < nodes:
                longest, nodes = span, count
            last[nums[v]] = depth + 1
            stack.append((~v, previous, 0, 0, 0, 0))
            for child, w in graph[v]:
                if child != parent:
                    stack.append((child, v, depth + 1, length + w, first, second))
        return [longest, nodes]
