# Time: O(m^2 * p^2 * t + v) for p pieces, m moves each, t seconds and v partial combinations
# Space: O(p^2 * m)
# Topic: Backtracking, Simulation, Bitmask
class Solution:
    def countCombinations(self, pieces: list[str], positions: list[list[int]]) -> int:
        straight = [(0, 1), (1, 0), (0, -1), (-1, 0)]
        diagonal = [(1, 1), (1, -1), (-1, 1), (-1, -1)]
        directions = {"rook": straight, "bishop": diagonal, "queen": straight + diagonal}

        def tracks(piece: str, r: int, c: int) -> list[list[tuple[int, int]]]:
            """Squares at seconds 0..7 for every destination."""
            found = [[(r, c)] * 8]
            for dr, dc in directions[piece]:
                for steps in range(1, 8):
                    if not (1 <= r + dr * steps <= 8 and 1 <= c + dc * steps <= 8):
                        break
                    walk = [min(t, steps) for t in range(8)]
                    found.append([(r + dr * t, c + dc * t) for t in walk])
            return found

        moves = [tracks(piece, r, c) for piece, (r, c) in zip(pieces, positions)]

        def count(piece: int, allowed: list[int]) -> int:
            """allowed[q] marks the moves of piece q that avoid every piece placed before."""
            if piece == len(moves) - 1:
                return allowed[piece].bit_count()
            total = 0
            for i, track in enumerate(moves[piece]):
                if allowed[piece] >> i & 1:
                    total += count(piece + 1, [mask & clear[piece, i, q] if q > piece else 0
                                               for q, mask in enumerate(allowed)])
            return total

        # clear[p, i, q]: moves of piece q that never share a square with move i of piece p.
        clear = {(p, i, q): sum(all(a != b for a, b in zip(track, other)) << j
                                for j, other in enumerate(moves[q]))
                 for p in range(len(moves)) for i, track in enumerate(moves[p])
                 for q in range(p + 1, len(moves))}
        return count(0, [(1 << len(options)) - 1 for options in moves])
