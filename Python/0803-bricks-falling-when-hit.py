# Time: O((m * n + h) * alpha(m * n)) for h hits
# Space: O(m * n)
# Topic: Graph, Union-Find, Matrix
class Solution:
    def hitBricks(self, grid: list[list[int]], hits: list[list[int]]) -> list[int]:
        cols = len(grid[0])
        width = cols + 1
        # An empty border keeps every neighbor lookup inside the list.
        bricks = [0] * width + [cell for row in grid for cell in (*row, 0)] + [0] * width
        targets = [(r + 1) * width + c for r, c in hits]
        removed = [bricks[cell] for cell in targets]
        for cell in targets:
            bricks[cell] = 0

        # Negative entries mark roots and store sizes; the last node is the ceiling.
        ceiling = len(bricks)
        parent = [-1] * (ceiling + 1)

        def find(node: int) -> int:
            while parent[node] >= 0:
                if parent[parent[node]] >= 0:
                    parent[node] = parent[parent[node]]
                node = parent[node]
            return node

        def join(cell: int, neighbors: tuple[int, ...]) -> None:
            if cell < 2 * width:
                neighbors += (ceiling,)
            for other in neighbors:
                if other == ceiling or bricks[other]:
                    a, b = find(cell), find(other)
                    if a != b:
                        if parent[a] > parent[b]:
                            a, b = b, a
                        parent[a] += parent[b]
                        parent[b] = a

        for cell in range(width, len(bricks) - width):
            if bricks[cell]:
                join(cell, (cell - 1, cell - width))
        # Undo the erasures backwards: bricks that rejoin the ceiling are those that fell.
        fallen = [0] * len(hits)
        stable = -parent[find(ceiling)]
        for i in range(len(hits) - 1, -1, -1):
            if removed[i]:
                cell = targets[i]
                bricks[cell] = 1
                join(cell, (cell - 1, cell + 1, cell - width, cell + width))
                after = -parent[find(ceiling)]
                fallen[i] = max(0, after - stable - 1)
                stable = after
        return fallen
