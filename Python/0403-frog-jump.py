# Time: O(n^2)
# Space: O(n^2)
# Topic: Dynamic Programming, Hash Table
class Solution:
    def canCross(self, stones: list[int]) -> bool:
        # arrivals[stone]: lengths of the jumps that can land on it.
        arrivals = {stone: set() for stone in stones}
        arrivals[0].add(0)
        for stone in stones:
            for last in arrivals[stone]:
                for jump in (last - 1, last, last + 1):
                    if jump > 0 and stone + jump in arrivals:
                        arrivals[stone + jump].add(jump)
        return bool(arrivals[stones[-1]])
