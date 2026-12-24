# Time: O(n^2 * k)
# Space: O(n * k)
# Topic: Dynamic Programming, String
class Solution:
    def getLengthOfOptimalCompression(self, s: str, k: int) -> int:
        n = len(s)
        # best[i][d]: shortest encoding of s[:i] with at most d deletions.
        best = [[0] * (k + 1)] + [[n] * (k + 1) for _ in range(n)]
        for i in range(1, n + 1):
            for d in range(k + 1):
                shortest = best[i - 1][d - 1] if d else n
                same = other = 0
                # The last run ends with s[i - 1] and absorbs equal letters; others are deleted.
                for j in range(i, 0, -1):
                    if s[j - 1] == s[i - 1]:
                        same += 1
                        digits = 0 if same == 1 else len(str(same))
                        shortest = min(shortest, best[j - 1][d - other] + 1 + digits)
                    else:
                        other += 1
                        if other > d:
                            break
                best[i][d] = shortest
        return best[n][k]
