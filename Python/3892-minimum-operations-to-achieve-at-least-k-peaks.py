# Time: O(n + k log n)
# Space: O(n)
# Topic: Heap (Priority Queue), Greedy, Linked List
from heapq import heapify, heappop, heappush


class Solution:
    def minOperations(self, nums: list[int], k: int) -> int:
        n = len(nums)
        if k > n // 2:
            return -1
        # Chosen peaks are never neighbors, so each one pays only for itself.
        cost = [max(0, max(nums[i - 1], nums[(i + 1) % n]) + 1 - x) for i, x in enumerate(nums)]
        left, right = [n - 1, *range(n - 1)], [*range(1, n), 0]
        heap = [(c, i) for i, c in enumerate(cost)]
        heapify(heap)
        gone = [False] * n
        total = 0
        for _ in range(k):
            while gone[heap[0][1]]:
                heappop(heap)
            c, i = heappop(heap)
            total += c
            # Later choosing this merged node swaps peak i for both of its neighbors.
            a, b = left[i], right[i]
            gone[a] = gone[b] = True
            cost[i] = cost[a] + cost[b] - c
            left[i], right[i] = left[a], right[b]
            right[left[i]] = left[right[i]] = i
            heappush(heap, (cost[i], i))
        return total
