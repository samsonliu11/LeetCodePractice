# Time: O(n^2 * k)
# Space: O(n^2)
# Topic: Dynamic Programming, String
class Solution:
    def palindromePartition(self, s: str, k: int) -> int:
        n = len(s)
        # changes[i][j]: mismatched mirror pairs of s[i:j + 1].
        changes = [[0] * n for _ in range(n)]
        for i in range(n - 2, -1, -1):
            for j in range(i + 1, n):
                changes[i][j] = changes[i + 1][j - 1] + (s[i] != s[j])

        # best[j]: cheapest split of s[:j + 1] into the current number of parts.
        best = changes[0]
        for parts in range(1, k):
            best = [min((best[i - 1] + changes[i][j] for i in range(parts, j + 1)),
                        default=float("inf")) for j in range(n)]
        return best[-1]
