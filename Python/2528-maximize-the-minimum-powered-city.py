# Time: O(n log k)
# Space: O(n)
# Topic: Binary Search, Greedy, Sliding Window, Difference Array
from itertools import accumulate


class Solution:
    def maxPower(self, stations: list[int], r: int, k: int) -> int:
        n = len(stations)
        sums = [0, *accumulate(stations)]
        power = [sums[min(n, i + r + 1)] - sums[max(0, i - r)] for i in range(n)]
        reach = 2 * r + 1

        def possible(level):
            added, active, left = [0] * n, 0, k
            for i, have in enumerate(power):
                if i >= reach:
                    active -= added[i - reach]
                missing = level - have - active
                if missing > 0:
                    # Build as far right as still helps city i.
                    left -= missing
                    if left < 0:
                        return False
                    added[i] = missing
                    active += missing
            return True

        low = min(power)
        high = low + k
        while low < high:
            level = (low + high + 1) // 2
            if possible(level):
                low = level
            else:
                high = level - 1
        return low
