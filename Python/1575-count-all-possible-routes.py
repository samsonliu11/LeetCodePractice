# Time: O(n^2 * fuel)
# Space: O(n * fuel)
# Topic: Dynamic Programming, Memoization
class Solution:
    def countRoutes(self, locations: list[int], start: int, finish: int, fuel: int) -> int:
        mod = 10**9 + 7
        # Only trips that fit in the tank matter; distances are positive, so fuel orders the states.
        trips = [[(abs(here - there), j) for j, there in enumerate(locations)
                  if 0 < abs(here - there) <= fuel] for here in locations]
        # ways[used][i]: routes from start to city i that burn exactly `used` fuel.
        ways = [[0] * len(locations) for _ in range(fuel + 1)]
        ways[0][start] = 1
        for used, row in enumerate(ways):
            for i, count in enumerate(row):
                if count:
                    count %= mod
                    for distance, j in trips[i]:
                        if used + distance <= fuel:
                            ways[used + distance][j] += count
        return sum(row[finish] for row in ways) % mod
