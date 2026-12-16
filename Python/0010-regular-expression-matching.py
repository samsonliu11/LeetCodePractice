# Time: O(m * n)
# Space: O(n)
# Topic: Dynamic Programming


class Solution:
    def isMatch(self, s: str, p: str) -> bool:
        m, n = len(s), len(p)
        # dp[j]: does s[i:] match p[j:], filled from the end of s backwards.
        nxt = [False] * (n + 1)
        nxt[n] = True
        for j in range(n - 1, -1, -1):
            nxt[j] = j + 1 < n and p[j + 1] == "*" and nxt[j + 2]
        for i in range(m - 1, -1, -1):
            cur = [False] * (n + 1)
            for j in range(n - 1, -1, -1):
                first = p[j] == s[i] or p[j] == "."
                if j + 1 < n and p[j + 1] == "*":
                    cur[j] = cur[j + 2] or (first and nxt[j])
                else:
                    cur[j] = first and nxt[j + 1]
            nxt = cur
        return nxt[0]
