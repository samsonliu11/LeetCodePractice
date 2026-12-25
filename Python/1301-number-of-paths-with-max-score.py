# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Matrix, Counting
class Solution:
    def pathsWithMaxScore(self, board: list[str]) -> list[int]:
        mod = 10**9 + 7
        n = len(board)
        # below[c]: best score and path count from the start to column c of the row underneath.
        blocked = (-1, 0)
        below = [blocked] * (n + 1)
        for r in range(n - 1, -1, -1):
            current = [blocked] * (n + 1)
            for c in range(n - 1, -1, -1):
                cell = board[r][c]
                if cell == 'S':
                    current[c] = 0, 1
                elif cell != 'X':
                    sources = below[c], current[c + 1], below[c + 1]
                    score = max(source[0] for source in sources)
                    if score >= 0:
                        ways = sum(count for best, count in sources if best == score) % mod
                        current[c] = score + (int(cell) if cell != 'E' else 0), ways
            below = current
        score, ways = below[0]
        return [max(score, 0), ways]
