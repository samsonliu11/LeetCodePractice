# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Heap, Sorting
from heapq import heapify, heappushpop


class Solution:
    def mincostToHireWorkers(self, quality: list[int], wage: list[int], k: int) -> float:
        # The highest wage-to-quality ratio in the group fixes everyone's rate.
        workers = sorted(zip(quality, wage), key=lambda worker: worker[1] / worker[0])
        chosen = [-q for q, _ in workers[:k]]
        heapify(chosen)
        total = -sum(chosen)
        q, w = workers[k - 1]
        cheapest = total * w / q
        for q, w in workers[k:]:
            # With the rate rising, only shrinking the total quality can pay off.
            total += q + heappushpop(chosen, -q)
            cheapest = min(cheapest, total * w / q)
        return cheapest
