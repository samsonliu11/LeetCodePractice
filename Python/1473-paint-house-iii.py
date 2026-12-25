# Time: O(m * t * n) for m houses, target t and n colors
# Space: O(t * n)
# Topic: Dynamic Programming, Graph Coloring
class Solution:
    def minCost(self, houses: list[int], cost: list[list[int]], m: int, n: int, target: int) -> int:
        far = float("inf")
        # least[g][c]: cheapest painting so far with g neighborhoods ending in color c.
        least = [[far] * n for _ in range(target + 1)]
        least[0] = [0] * n
        for house, (painted, prices) in enumerate(zip(houses, cost)):
            following = [[far] * n for _ in range(target + 1)]
            for groups in range(1, target + 1):
                previous = least[groups - 1]
                # The best other color is the overall best, or the second best for that color itself.
                best = min(range(n), key=previous.__getitem__)
                second = min((x for c, x in enumerate(previous) if c != best), default=far if house or groups > 1 else 0)
                for c in range(n) if not painted else (painted - 1,):
                    fresh = second if c == best else previous[best]
                    following[groups][c] = min(least[groups][c], fresh) + (0 if painted else prices[c])
            least = following
            # Zero neighborhoods are possible only before the first house.
            least[0] = [far] * n
        answer = min(least[target])
        return answer if answer < far else -1
