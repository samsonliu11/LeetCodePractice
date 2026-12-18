# Time: O(m * n)
# Space: O(n)
# Topic: Greedy

class Solution:
    def isMatch(self, s: str, p: str) -> bool:
        i = j = 0
        star = -1
        mark = 0
        while i < len(s):
            if j < len(p) and (p[j] == "?" or p[j] == s[i]):
                i += 1
                j += 1
            elif j < len(p) and p[j] == "*":
                star, mark = j, i
                j += 1
            elif star != -1:
                # Let the most recent star absorb one more character and retry after it.
                mark += 1
                i, j = mark, star + 1
            else:
                return False
        while j < len(p) and p[j] == "*":
            j += 1
        return j == len(p)
