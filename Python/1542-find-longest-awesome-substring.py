# Time: O(n + d * 2^d) for d = 10 digits
# Space: O(2^d)
# Topic: Bit Manipulation, Hash Table, Prefix Sum
class Solution:
    def longestAwesome(self, s: str) -> int:
        # The shortest and longest prefix for every set of digits with odd counts.
        first, last = {0: 0}, {0: 0}
        parities = 0
        for end, digit in enumerate(s, 1):
            parities ^= 1 << int(digit)
            first.setdefault(parities, end)
            last[parities] = end
        # A palindrome allows at most one digit with an odd count.
        return max(
            end - first[start]
            for parities, end in last.items()
            for start in (parities, *(parities ^ 1 << bit for bit in range(10)))
            if start in first
        )
