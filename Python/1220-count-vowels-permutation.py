# Time: O(n)
# Space: O(1)
# Topic: Dynamic Programming, Counting
class Solution:
    def countVowelPermutation(self, n: int) -> int:
        mod = 10**9 + 7
        # Counts of valid strings by first letter; each update prepends a letter to its followers.
        a = e = i = o = u = 1
        for _ in range(n - 1):
            a, e, i, o, u = e, (a + i) % mod, (a + e + o + u) % mod, (i + u) % mod, a
        return (a + e + i + o + u) % mod
