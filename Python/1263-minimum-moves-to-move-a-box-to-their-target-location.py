# Time: O((mn)^2)
# Space: O((mn)^2)
# Topic: Matrix, Breadth-First Search
from collections import deque


class Solution:
    def minPushBox(self, grid: list[list[str]]) -> int:
        width = len(grid[0]) + 1
        # A trailing wall column and a wall row stop both edges, also for index -1.
        cells = "".join("".join(row) + "#" for row in grid) + "#" * width
        player, box, target = (cells.index(mark) for mark in "SBT")
        size = len(cells)

        # 0-1 BFS over (box, player): walking is free, pushing costs one.
        pending = deque([(0, box, player)])
        done = bytearray(size * size)
        while pending:
            pushes, box, player = pending.popleft()
            if box == target:
                return pushes
            if done[box * size + player]:
                continue
            done[box * size + player] = 1
            for step in (1, -1, width, -width):
                to = player + step
                if cells[to] == "#":
                    continue
                if to != box:
                    if not done[box * size + to]:
                        pending.appendleft((pushes, box, to))
                elif cells[box + step] != "#":
                    pending.append((pushes + 1, box + step, to))
        return -1
