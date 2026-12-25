# Time: O(n^4 log n) at most, far fewer states occur
# Space: O(n^2 log n)
# Topic: Dynamic Programming, Memoization, Simulation
from functools import cache


class Solution:
    def earliestAndLatest(self, n: int, firstPlayer: int, secondPlayer: int) -> list[int]:

        @cache
        def rounds(size, i, j):
            if i + j == size + 1:
                return 1, 1
            # Mirror the row so that i is nearer to its end than j.
            if i > size + 1 - j:
                i, j = size + 1 - j, size + 1 - i
            # inner: players between i and j whose rivals are elsewhere, so any number may survive.
            mirror = size + 1 - j
            inner, fixed = j - i - 1, 0
            if j > mirror:
                # Those between j and its mirror meet each other; half of them survive.
                inner, fixed = mirror - i - 1, (j - mirror) // 2
            options = [rounds((size + 1) // 2, ahead + 1, ahead + between + fixed + 2)
                       for ahead in range(i) for between in range(inner + 1)]
            return 1 + min(low for low, _ in options), 1 + max(high for _, high in options)

        return list(rounds(n, firstPlayer, secondPlayer))
