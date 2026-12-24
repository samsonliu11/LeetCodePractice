# Time: O((m + n)^2)
# Space: O(m + n)
# Topic: Dynamic Programming, String
class Solution:
    def longestPalindrome(self, word1: str, word2: str) -> int:
        text = word1 + word2
        n, border = len(text), len(word1)
        # longest[j] is the longest palindromic subsequence of text[i..j] for the current i.
        longest = [0] * n
        best = 0
        for i in range(n - 1, -1, -1):
            letter = text[i]
            inner, left = 0, 1
            longest[i] = 1
            for j in range(i + 1, n):
                below = longest[j]
                if text[j] == letter:
                    left = inner + 2
                    # Outer letters from different words make both subsequences non-empty.
                    if i < border <= j and left > best:
                        best = left
                elif below > left:
                    left = below
                longest[j] = left
                inner = below
        return best
