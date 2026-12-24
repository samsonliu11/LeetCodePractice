# Time: O(n^2 * alpha(n))
# Space: O(n^2)
# Topic: Graph, Union-Find, Matrix
class Solution:
    def swimInWater(self, grid: list[list[int]]) -> int:
        n = len(grid)
        # Elevations are a permutation, so each one names its cell and the minute it floods.
        flooded = [0] * (n * n)
        for r, row in enumerate(grid):
            for c, elevation in enumerate(row):
                flooded[elevation] = (r, c)
        start, target = grid[0][0], grid[-1][-1]
        root = list(range(n * n))

        def find(node: int) -> int:
            while root[node] != node:
                root[node] = root[root[node]]
                node = root[node]
            return node

        for time, (r, c) in enumerate(flooded):
            for y, x in ((r - 1, c), (r + 1, c), (r, c - 1), (r, c + 1)):
                if 0 <= y < n and 0 <= x < n and grid[y][x] < time:
                    root[find(grid[y][x])] = find(time)
            if find(start) == find(target):
                return time
        return -1
