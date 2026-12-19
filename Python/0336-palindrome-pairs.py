# Time: O(n * k^2)
# Space: O(n * k)
# Topic: Advanced String Algorithms, Hash Table


class Solution:
    def palindromePairs(self, words: list[str]) -> list[list[int]]:
        index = {w: i for i, w in enumerate(words)}
        result = []
        for i, w in enumerate(words):
            for j in range(len(w) + 1):
                prefix, suffix = w[:j], w[j:]
                # A palindromic prefix can sit in the middle of rev(suffix) + w.
                if prefix == prefix[::-1]:
                    k = index.get(suffix[::-1])
                    if k is not None and k != i:
                        result.append([k, i])
                # j < len(w) keeps equal-length pairs from being reported twice.
                if j < len(w) and suffix == suffix[::-1]:
                    k = index.get(prefix[::-1])
                    if k is not None and k != i:
                        result.append([i, k])
        return result
