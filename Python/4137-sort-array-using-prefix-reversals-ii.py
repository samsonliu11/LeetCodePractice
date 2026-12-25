# Time: O(n! * n log(n!))
# Space: O(n! * n)
# Topic: Graph, Shortest Path, Heap (Priority Queue)
from heapq import heappop, heappush


class Solution:
    def sortArray(self, nums: list[int], pre: list[int], cost: list[int]) -> int:
        start, goal = tuple(nums), tuple(sorted(nums))
        # Reversing a single element changes nothing.
        moves = [(size, price) for size, price in zip(pre, cost) if size > 1]
        best, heap = {start: 0}, [(0, start)]
        while heap:
            paid, state = heappop(heap)
            if state == goal:
                return paid
            if paid > best[state]:
                continue
            for size, price in moves:
                following = state[size - 1::-1] + state[size:]
                if paid + price < best.get(following, float("inf")):
                    best[following] = paid + price
                    heappush(heap, (paid + price, following))
        return -1
