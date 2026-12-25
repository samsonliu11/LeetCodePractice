# Time: O(n)
# Space: O(n)
# Topic: String Matching, String
class Solution:
    def minimumTimeToInitialState(self, word: str, k: int) -> int:
        n = len(word)
        border, j = [0] * (n + 1), 0
        for i in range(1, n):
            while j and word[i] != word[j]:
                j = border[j]
            if word[i] == word[j]:
                j += 1
            border[i + 1] = j
        # What survives t steps must be a prefix; borders list those lengths, longest first.
        keep = border[n]
        while keep and (n - keep) % k:
            keep = border[keep]
        return (n - keep + k - 1) // k
