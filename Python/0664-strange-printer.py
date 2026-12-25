# Time: O(n^3)
# Space: O(n^2)
# Topic: Interval DP, String
class Solution:
    def strangePrinter(self, s: str) -> int:
        # Repeats of a neighbor never need a turn of their own.
        text = "".join(c for i, c in enumerate(s) if i == 0 or s[i - 1] != c)
        n = len(text)
        # turns[i][j] covers text[i:j]; empty ranges cost nothing.
        turns = [[0] * (n + 1) for _ in range(n + 1)]
        for i in range(n - 1, -1, -1):
            row, below = turns[i], turns[i + 1]
            for j in range(i + 1, n + 1):
                # The turn that prints text[i] may run on and also print an equal letter at m.
                best = 1 + below[j]
                for m in range(i + 2, j):
                    if text[m] == text[i]:
                        best = min(best, below[m] + turns[m][j])
                row[j] = best
        return turns[0][n]
