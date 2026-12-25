# Time: O(m^2) for m distinct requested floors
# Space: O(m)
# Topic: Dynamic Programming, Intervals, Sorting
class Solution:
    def elevatorRequests(self, n: int, start: int, requests: list[list[int]]) -> int:
        latest = {}
        for arrival, floor in requests:
            latest[floor] = max(latest.get(floor, 0), arrival)
        floors = sorted(latest)
        release = [latest[floor] for floor in floors]
        m, far = len(floors), float("inf")
        # Floors can be finished from the outside in, so the open ones are always a range.
        # low[l], high[l]: earliest time with size floors from l open, standing just below or above them.
        low, high = [far] * (m + 1), [far] * (m + 1)
        for size in range(m - 1, -1, -1):
            next_low, next_high = [far] * (m + 1), [far] * (m + 1)
            for l in range(m - size):
                # The previous range held one more floor: l .. l + size.
                r = l + size
                if size == m - 1:
                    down, up = abs(start - floors[l]), abs(start - floors[r])
                else:
                    below = floors[l - 1] if l else 0
                    above = floors[r + 1] if r + 1 < m else 0
                    down = min(low[l] + floors[l] - below, high[l] + above - floors[l])
                    up = min(low[l] + floors[r] - below, high[l] + above - floors[r])
                next_low[l + 1] = max(down, release[l])
                next_high[l] = min(next_high[l], max(up, release[r]))
            low, high = next_low, next_high
        return min(low + high)
