# Time: O(n + log k)
# Space: O(n)
# Topic: String Matching, Math, Combinatorics
class Solution:
    def numberOfWays(self, s: str, t: str, k: int) -> int:
        mod, n = 1_000_000_007, len(s)
        # Border table of t, then its occurrences in s + s give the shifts that produce t.
        border, j = [0] * (n + 1), 0
        for i in range(1, n):
            while j and t[i] != t[j]:
                j = border[j]
            j += t[i] == t[j]
            border[i + 1] = j
        shifts, j = 0, 0
        for c in s + s[:-1]:
            while j and (j == n or c != t[j]):
                j = border[j]
            j += c == t[j]
            shifts += j == n
        # Walks of k nonzero rotations ending at one fixed nonzero shift; shift 0 differs by (-1)^k.
        sign = -1 if k % 2 else 1
        other = (pow(n - 1, k, mod) - sign) * pow(n, -1, mod)
        return (shifts * other + (s == t) * sign) % mod
