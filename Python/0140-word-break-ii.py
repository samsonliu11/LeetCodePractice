# Time: O(n * L^2 + A * n) for longest word L and A answers
# Space: O(A * n)
# Topic: Dynamic Programming, Backtracking
class Solution:
    def wordBreak(self, s: str, wordDict: list[str]) -> list[str]:
        words = set(wordDict)
        longest = max(map(len, words))
        n = len(s)
        # sentences[i] lists every segmentation of s[i:].
        sentences = [[] for _ in range(n)] + [[""]]
        reachable = [True] + [False] * n
        for start in range(n):
            if reachable[start]:
                for end in range(start + 1, min(n, start + longest) + 1):
                    if s[start:end] in words:
                        reachable[end] = True
        if not reachable[n]:
            return []
        for start in range(n - 1, -1, -1):
            if not reachable[start]:
                continue
            for end in range(start + 1, min(n, start + longest) + 1):
                word = s[start:end]
                if word in words:
                    for rest in sentences[end]:
                        sentences[start].append(f"{word} {rest}" if rest else word)
        return sentences[0]
