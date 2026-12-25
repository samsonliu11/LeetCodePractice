# Time: O(p * b + 2^p * p^2) for p pawns and b board cells
# Space: O(2^p * p)
# Topic: Breadth-First Search, Dynamic Programming, Bitmask, Game Theory
from operator import add


class Solution:
    def maxMoves(self, kx: int, ky: int, positions: list[list[int]]) -> int:
        # The board is one integer; two spare columns stop moves from wrapping around.
        width, size = 52, 50
        board = sum(((1 << size) - 1) << width * x for x in range(size))
        jumps = [width * dx + dy for dx, dy in ((1, 2), (2, 1), (2, -1), (1, -2))]
        cells = [1 << width * x + y for x, y in positions + [[kx, ky]]]

        def distances(source):
            # Expand the whole front at once until every target is reached.
            found, front, seen, moves = [0] * len(cells), source, source, 0
            missing = sum(cells) & ~source
            while missing:
                moves += 1
                spread = 0
                for jump in jumps:
                    spread |= front << jump | front >> jump
                front = spread & board & ~seen
                seen |= front
                if front & missing:
                    missing &= ~front
                    for i, cell in enumerate(cells):
                        if cell & front:
                            found[i] = moves
            return found

        p = len(positions)
        distance = [distances(cell) for cell in cells]
        # best[left][i]: moves still made when the pawns in left remain and the knight is at i.
        best = [[0] * (p + 1) for _ in range(1 << p)]
        for left in range(1, 1 << p):
            pawns = [j for j in range(p) if left >> j & 1]
            later = [best[left ^ 1 << j][j] for j in pawns]
            pick = max if (p - len(pawns)) % 2 == 0 else min
            row = best[left]
            for i in range(p + 1) if len(pawns) == p else [i for i in range(p) if not left >> i & 1]:
                there = distance[i]
                row[i] = pick(map(add, later, [there[j] for j in pawns]))
        return best[-1][p]
