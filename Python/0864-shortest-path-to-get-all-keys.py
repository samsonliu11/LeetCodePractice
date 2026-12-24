# Time: O(m * n * 2^k) for k keys
# Space: O(m * n * 2^k)
# Topic: Breadth-First Search, Bitmask, Matrix
class Solution:
    def shortestPathAllKeys(self, grid: list[str]) -> int:
        # A wall border removes all bounds checks from the search.
        width = len(grid[0]) + 1
        cells = "#" * width + "".join(row + "#" for row in grid) + "#" * width
        keys = [c for c in cells if c.islower()]
        everything = (1 << len(keys)) - 1
        gained = [1 << ord(c) - ord("a") if c.islower() else 0 for c in cells]
        required = [1 << ord(c) - ord("A") if c.isupper() else 0 for c in cells]

        start = (cells.index("@"), 0)
        seen = {start}
        layer = [start]
        moves = 0
        while layer:
            moves += 1
            following = []
            for cell, held in layer:
                for step in (1, -1, width, -width):
                    after = cell + step
                    if cells[after] == "#" or required[after] & ~held:
                        continue
                    state = (after, held | gained[after])
                    if state in seen:
                        continue
                    if state[1] == everything:
                        return moves
                    seen.add(state)
                    following.append(state)
            layer = following
        return -1
