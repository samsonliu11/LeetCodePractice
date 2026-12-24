# Time: O(m * n * log(m * n))
# Space: O(m * n)
# Topic: Heap, Matrix
from heapq import heapify, heappop, heappush


class Solution:
    def trapRainWater(self, heightMap: list[list[int]]) -> int:
        rows, cols = len(heightMap), len(heightMap[0])
        width = cols + 1
        # Heights become -1 once visited; the border starts out visited.
        heights = [-1] * width + [h for row in heightMap for h in (*row, -1)] + [-1] * width
        rim = []
        for r in range(rows):
            for c in range(cols) if r in (0, rows - 1) else {0, cols - 1}:
                cell = (r + 1) * width + c
                rim.append((heights[cell], cell))
                heights[cell] = -1
        heapify(rim)
        water = 0
        while rim:
            # The lowest rim cell bounds the water level of everything behind it.
            level, cell = heappop(rim)
            for inner in (cell - 1, cell + 1, cell - width, cell + width):
                height = heights[inner]
                if height < 0:
                    continue
                heights[inner] = -1
                if height < level:
                    water += level - height
                    height = level
                heappush(rim, (height, inner))
        return water
