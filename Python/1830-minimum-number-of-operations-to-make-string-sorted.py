# Time: O(a * n) for alphabet size a
# Space: O(a + n)
# Topic: Math, Combinatorics, String
class Solution:
    def makeStringSorted(self, s: str) -> int:
        mod = 10**9 + 7
        inverse = [0, 1]
        for i in range(2, len(s) + 1):
            inverse.append((mod - mod // i) * inverse[mod % i] % mod)

        # Each operation steps to the previous permutation, so the answer is the rank of s.
        count = [0] * 26
        rank, ways = 0, 1
        for size, letter in enumerate(reversed(s)):
            index = ord(letter) - 97
            count[index] += 1
            # ways = size! / product of count!; a smaller first letter replaces one factor count!
            # by (count - 1)!, so together those letters contribute ways * their number.
            ways = ways * max(size, 1) * inverse[count[index]] % mod
            rank += ways * sum(count[:index])
        return rank % mod
