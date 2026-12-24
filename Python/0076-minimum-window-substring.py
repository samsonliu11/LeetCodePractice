# Time: O(m + n)
# Space: O(A) for alphabet size A
# Topic: Sliding Window, Hash Table
from collections import Counter


class Solution:
    def minWindow(self, s: str, t: str) -> str:
        # needed[c] goes negative while the window holds more copies of c than required.
        needed = Counter(t)
        missing = len(t)
        left = 0
        best = None
        for right, letter in enumerate(s):
            if needed[letter] > 0:
                missing -= 1
            needed[letter] -= 1
            if missing:
                continue
            while needed[s[left]] < 0:
                needed[s[left]] += 1
                left += 1
            if best is None or right - left < best[1] - best[0]:
                best = (left, right)
        return "" if best is None else s[best[0]:best[1] + 1]
