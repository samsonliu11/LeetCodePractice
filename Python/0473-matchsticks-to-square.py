# Time: O(n * 2^n)
# Space: O(2^n)
# Topic: Bitmask DP

class Solution:
    def makesquare(self, matchsticks: list[int]) -> bool:
        total = sum(matchsticks)
        if total % 4:
            return False
        side = total // 4
        if max(matchsticks) > side:
            return False
        n = len(matchsticks)
        # fill[mask] is the length on the current open side; the used total fixes which side it is.
        fill = [-1] * (1 << n)
        fill[0] = 0
        for mask in range(1 << n):
            cur = fill[mask]
            if cur < 0:
                continue
            for i in range(n):
                bit = 1 << i
                if mask & bit or fill[mask | bit] >= 0:
                    continue
                if cur + matchsticks[i] <= side:
                    fill[mask | bit] = (cur + matchsticks[i]) % side
        return fill[-1] == 0
