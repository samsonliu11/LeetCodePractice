# Time: O(b^2) for b blocked squares
# Space: O(b^2)
# Topic: Matrix, Breadth-First Search, Hash Table
class Solution:
    def isEscapePossible(
        self, blocked: list[list[int]], source: list[int], target: list[int]
    ) -> bool:
        size = 10**6
        walls = {(x, y) for x, y in blocked}
        # b squares can close off at most b(b - 1)/2 cells: a diagonal cutting a corner.
        limit = len(walls) * (len(walls) - 1) // 2

        def flood(start: tuple[int, int], goal: tuple[int, int]) -> tuple[bool, bool]:
            """Return whether the goal was met and whether the start is not enclosed."""
            seen, stack = {start}, [start]
            while stack:
                if len(seen) > limit:
                    return False, True
                x, y = stack.pop()
                for cell in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if cell == goal:
                        return True, True
                    if (0 <= cell[0] < size and 0 <= cell[1] < size
                            and cell not in walls and cell not in seen):
                        seen.add(cell)
                        stack.append(cell)
            return False, False

        begin, end = tuple(source), tuple(target)
        met, free = flood(begin, end)
        return met or (free and flood(end, begin)[1])
