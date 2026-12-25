# Time: O(mn log(mn))
# Space: O(mn)
# Topic: Matrix, Dijkstra, Heap
from heapq import heappop, heappush
from typing import List


class Solution:
    def minimumTime(self, grid: List[List[int]]) -> int:
        rows, cols = len(grid), len(grid[0])
        # With one open neighbor, time can be burned by stepping back and forth.
        if grid[0][1] > 1 and grid[1][0] > 1:
            return -1
        # A trailing column and row of sentinels stop all four edges, also for index -1.
        width = cols + 1
        opens = [gate for row in grid for gate in (*row, -1)] + [-1] * width
        goal = rows * width - 2
        heap = [(0, 0)]
        opens[0] = -1
        while heap:
            time, cell = heappop(heap)
            if cell == goal:
                return time
            for to in (cell + 1, cell - 1, cell + width, cell - width):
                gate = opens[to]
                if gate >= 0:
                    # Waiting happens in pairs of moves, which preserves parity.
                    arrival = time + 1
                    if gate > arrival:
                        arrival = gate + ((gate - arrival) & 1)
                    # All ways in cost the same offset, so the first discovery is final.
                    opens[to] = -1
                    heappush(heap, (arrival, to))
        return -1
