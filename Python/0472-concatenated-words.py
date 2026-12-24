# Time: O(T * L) substrings examined for T total letters and maximum length L
# Space: O(T)
# Topic: Dynamic Programming, Hash Table, String
class Solution:
    def findAllConcatenatedWordsInADict(self, words: list[str]) -> list[str]:
        known = set(words)
        return [word for word in words if self._splits(word, known)]

    def _splits(self, word: str, known: set[str]) -> bool:
        n = len(word)
        # Prefix lengths that decompose into dictionary words.
        reachable = [0]
        for end in range(1, n + 1):
            for start in reversed(reachable):
                # The word itself is not an admissible piece.
                if end - start < n and word[start:end] in known:
                    if end == n:
                        return True
                    reachable.append(end)
                    break
        return False
