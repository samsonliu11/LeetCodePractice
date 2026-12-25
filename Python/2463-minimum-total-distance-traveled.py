# Time: O(n log n + mn) for n robots and m factories
# Space: O(n)
# Topic: Dynamic Programming, Monotonic Deque, Sorting
from collections import deque


class Solution:
    def minimumTotalDistance(self, robot: list[int], factory: list[list[int]]) -> int:
        robots = sorted(robot)
        # cost[i]: cheapest repair of the i leftmost robots by the factories seen so far.
        cost = [0] + [float("inf")] * len(robots)
        for position, limit in sorted(factory):
            # A factory takes a consecutive run j..i-1, costing travel(i) - travel(j),
            # so its best start j is a sliding window minimum of cost[j] - travel(j).
            window = deque([(0, 0)])
            travel = 0
            for i, place in enumerate(robots, 1):
                travel += abs(place - position)
                key = cost[i] - travel
                while window and window[-1][1] >= key:
                    window.pop()
                window.append((i, key))
                if window[0][0] < i - limit:
                    window.popleft()
                cost[i] = travel + window[0][1]
        return cost[-1]
