# Time: O(t * log c + n * log c) for t tires and change time c
# Space: O(n + log c)
# Topic: Dynamic Programming, Precomputation
class Solution:
    def minimumFinishTime(self, tires: list[list[int]], changeTime: int, numLaps: int) -> int:
        far = float("inf")
        # stint[x]: least time for x laps in a row on one tire.
        stint = [far] * 20
        for first, ratio in set(map(tuple, tires)):
            lap = total = first
            x = 1
            # Beyond this a fresh copy of the same tire is no worse.
            while lap <= first + changeTime:
                if total < stint[x]:
                    stint[x] = total
                x += 1
                lap *= ratio
                total += lap
        best = [-changeTime] + [far] * numLaps
        for laps in range(1, numLaps + 1):
            best[laps] = changeTime + min(best[laps - x] + stint[x] for x in range(1, min(laps, 19) + 1))
        return best[numLaps]
