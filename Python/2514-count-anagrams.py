# Time: O(n + log p) for modulus p
# Space: O(1) besides the words
# Topic: Math, Combinatorics, Counting
class Solution:
    def countAnagrams(self, s: str) -> int:
        mod = 10**9 + 7
        numerator = denominator = 1
        for word in s.split():
            seen = {}
            # Multiplies length! and every letter's count! one factor at a time.
            for size, letter in enumerate(word, 1):
                seen[letter] = seen.get(letter, 0) + 1
                numerator = numerator * size % mod
                denominator = denominator * seen[letter] % mod
        # All factors are below the prime modulus, so the denominator is invertible.
        return numerator * pow(denominator, -1, mod) % mod
