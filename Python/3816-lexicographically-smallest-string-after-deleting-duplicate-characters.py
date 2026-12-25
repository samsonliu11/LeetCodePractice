# Time: O(n)
# Space: O(n)
# Topic: Stack, Greedy, String
from collections import Counter


class Solution:
    def lexSmallestAfterDeletion(self, s: str) -> str:
        # copies counts what is kept so far plus what is still to come.
        copies, kept = Counter(s), []
        for c in s:
            while kept and kept[-1] > c and copies[kept[-1]] > 1:
                copies[kept.pop()] -= 1
            kept.append(c)
        # A proper prefix is smaller still.
        while copies[kept[-1]] > 1:
            copies[kept.pop()] -= 1
        return "".join(kept)
