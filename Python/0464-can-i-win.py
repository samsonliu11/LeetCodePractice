# Time: O(m * 2^m)
# Space: O(2^m)
# Topic: Game Theory

from functools import lru_cache


class Solution:
    def canIWin(self, maxChoosableInteger: int, desiredTotal: int) -> bool:
        m = maxChoosableInteger
        if desiredTotal <= 0:
            return True
        if m * (m + 1) // 2 < desiredTotal:
            return False

        # The used set fixes the remaining target, so the mask alone is the state.
        @lru_cache(maxsize=None)
        def wins(used, remaining):
            for i in range(m, 0, -1):
                bit = 1 << i
                if used & bit:
                    continue
                if i >= remaining or not wins(used | bit, remaining - i):
                    return True
            return False

        return wins(0, desiredTotal)
