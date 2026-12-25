# Time: O(t log t + t * d * mn / w) for t trees, longest walk d and word size w
# Space: O(mn)
# Topic: Matrix, Breadth-First Search, Sorting
class Solution:
    def cutOffTree(self, forest: list[list[int]]) -> int:
        # One spare column per row keeps horizontal shifts from wrapping onto the next row.
        width = len(forest[0]) + 1
        cells = [(height, 1 << r * width + c)
                 for r, row in enumerate(forest) for c, height in enumerate(row) if height]
        walkable = sum(bit for _, bit in cells)

        def distance(start: int, goal: int) -> int:
            # Bit-parallel BFS: a whole frontier advances with four shifts.
            frontier, unseen, steps = start, walkable, 0
            while frontier:
                if frontier & goal:
                    return steps
                unseen &= ~frontier
                frontier = unseen & (frontier << 1 | frontier >> 1
                                     | frontier << width | frontier >> width)
                steps += 1
            return -1

        if not walkable & 1:
            return -1
        position, total = 1, 0
        for _, tree in sorted(cell for cell in cells if cell[0] > 1):
            steps = distance(position, tree)
            if steps < 0:
                return -1
            total += steps
            position = tree
        return total
