# Time: O(n)
# Space: O(a) for alphabet size a
# Topic: Dynamic Programming, Hash Table, String
class Solution:
    def appealSum(self, s: str) -> int:
        last = {}
        total = ending = 0
        for i, c in enumerate(s):
            # c is new exactly for the substrings that start after its previous copy.
            ending += i - last.get(c, -1)
            last[c] = i
            total += ending
        return total
