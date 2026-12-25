# Time: O(n^2)
# Space: O(n)
# Topic: Matrix, Math
class Solution:
    def movesToChessboard(self, board: list[list[int]]) -> int:
        def swaps(lines: list[tuple[int, ...]]) -> int:
            """Fewest swaps that make the lines alternate, or -1."""
            size, first = len(lines), lines[0]
            opposite = tuple(1 - bit for bit in first)
            same = lines.count(first)
            # Only two complementary line patterns can occur, in balanced numbers.
            if same + lines.count(opposite) != size or abs(2 * same - size) > 1:
                return -1
            # Lines equal to the first that stand on even positions, where they may belong.
            placed = sum(line == first for line in lines[::2])
            if size % 2 == 0:
                return min(placed, same - placed)
            # With odd size the more frequent pattern must take the even positions.
            return same - placed if 2 * same > size else placed

        rows = swaps([tuple(row) for row in board])
        columns = swaps(list(zip(*board)))
        return -1 if rows < 0 or columns < 0 else rows + columns
