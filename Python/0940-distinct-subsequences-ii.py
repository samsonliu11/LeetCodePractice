# Time: O(n)
# Space: O(A) for alphabet size A
# Topic: Dynamic Programming, Counting, String
class Solution:
    def distinctSubseqII(self, s: str) -> int:
        mod = 10**9 + 7
        # ending[c] counts distinct non-empty subsequences that end with c.
        ending = {}
        total = 0
        for letter in s:
            # Appending to everything seen so far regenerates all earlier ones ending with this letter.
            fresh = total + 1
            total = (total + fresh - ending.get(letter, 0)) % mod
            ending[letter] = fresh
        return total
