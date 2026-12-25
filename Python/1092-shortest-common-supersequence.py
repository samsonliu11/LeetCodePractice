# Time: O(m * n)
# Space: O(m * n)
# Topic: Dynamic Programming, String
class Solution:
    def shortestCommonSupersequence(self, str1: str, str2: str) -> str:
        m, n = len(str1), len(str2)
        # common[i][j]: longest common subsequence of str1[i:] and str2[j:].
        common = [[0] * (n + 1) for _ in range(m + 1)]
        for i in range(m - 1, -1, -1):
            row, below = common[i], common[i + 1]
            for j in range(n - 1, -1, -1):
                if str1[i] == str2[j]:
                    row[j] = below[j + 1] + 1
                else:
                    row[j] = below[j] if below[j] > row[j + 1] else row[j + 1]

        merged, i, j = [], 0, 0
        while i < m and j < n:
            # Shared letters are written once; otherwise skip where nothing in common is lost.
            if str1[i] == str2[j]:
                merged.append(str1[i])
                i += 1
                j += 1
            elif common[i + 1][j] >= common[i][j + 1]:
                merged.append(str1[i])
                i += 1
            else:
                merged.append(str2[j])
                j += 1
        return "".join(merged) + str1[i:] + str2[j:]
