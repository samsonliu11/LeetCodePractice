# Time: O(n^2)
# Space: O(n^2)
# Topic: Graph, Breadth-First Search, Matrix
class Solution:
    def largestIsland(self, grid: list[list[int]]) -> int:
        width = len(grid) + 1
        # 0 is water, 1 is unlabeled land, larger values are island labels.
        cells = [0] * width + [cell for row in grid for cell in (*row, 0)] + [0] * width
        area = [0, 0]
        for start in range(width, len(cells) - width):
            if cells[start] != 1:
                continue
            label = len(area)
            cells[start] = label
            island = [start]
            for cell in island:
                for other in (cell - 1, cell + 1, cell - width, cell + width):
                    if cells[other] == 1:
                        cells[other] = label
                        island.append(other)
            area.append(len(island))

        best = max(area)
        for r in range(1, width):
            for cell in range(r * width, r * width + width - 1):
                if cells[cell] == 0:
                    around = {cells[cell - 1], cells[cell + 1], cells[cell - width], cells[cell + width]}
                    best = max(best, 1 + sum(area[label] for label in around))
        return best
