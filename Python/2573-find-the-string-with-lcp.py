# Time: O(n^2)
# Space: O(n)
# Topic: Greedy, String, Dynamic Programming
class Solution:
    def findTheString(self, lcp: list[list[int]]) -> str:
        n = len(lcp)
        word, letters = [""] * n, 0
        for i in range(n):
            if word[i]:
                continue
            if letters == 26:
                return ""
            letter = chr(97 + letters)
            letters += 1
            for j in range(i, n):
                if lcp[i][j]:
                    word[j] = letter
            if not word[i]:
                return ""
        # The matrix must be exactly the one this word produces.
        below = [0] * (n + 1)
        for i in range(n - 1, -1, -1):
            c = word[i]
            row = [length + 1 if c == other else 0 for other, length in zip(word, below[1:])]
            if row != lcp[i]:
                return ""
            below = row + [0]
        return "".join(word)
