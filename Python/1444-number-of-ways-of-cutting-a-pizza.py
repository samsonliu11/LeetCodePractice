# Time: O(k * rows * cols)
# Space: O(rows * cols)
# Topic: Dynamic Programming, Matrix, Prefix Sum
class Solution:
    def ways(self, pizza: list[str], k: int) -> int:
        mod = 10**9 + 7
        rows, cols = len(pizza), len(pizza[0])
        # apples[r][c]: apples in the remaining piece with its upper left corner at (r, c).
        apples = [[0] * (cols + 1) for _ in range(rows + 1)]
        for r in range(rows - 1, -1, -1):
            for c in range(cols - 1, -1, -1):
                apples[r][c] = ((pizza[r][c] == 'A') + apples[r + 1][c] + apples[r][c + 1]
                                - apples[r + 1][c + 1])

        ways = [[int(count > 0) for count in row] for row in apples]
        for _ in range(k - 1):
            after = [[0] * (cols + 1) for _ in range(rows + 1)]
            # Sums of ways strictly below, and the part of them reachable by a legal first cut.
            below, across = [0] * cols, [0] * cols
            for r in range(rows - 1, -1, -1):
                right = down = 0
                for c in range(cols - 1, -1, -1):
                    # A cut is legal once the piece given away contains an apple.
                    if apples[r][c] > apples[r + 1][c]:
                        across[c] = below[c]
                    if apples[r][c] > apples[r][c + 1]:
                        down = right
                    after[r][c] = (across[c] + down) % mod
                    below[c] += ways[r][c]
                    right += ways[r][c]
            ways = after
        return ways[0][0]
