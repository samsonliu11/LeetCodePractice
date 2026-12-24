# Time: O(n log M * log n) for maximum value M
# Space: O(n)
# Topic: Greedy, Heap
from heapq import heapify, heapreplace


class Solution:
    def minimumDeviation(self, nums: list[int]) -> int:
        # Start every element at its largest reachable value, so only halving remains; duplicates add nothing.
        heap = list({-(num * 2 if num % 2 else num) for num in nums})
        smallest = -max(heap)
        heapify(heap)
        deviation = -heap[0] - smallest
        while heap[0] % 2 == 0:
            half = -heap[0] // 2
            smallest = min(smallest, half)
            heapreplace(heap, -half)
            deviation = min(deviation, -heap[0] - smallest)
        # An odd maximum is already minimal, so no further operation can help.
        return deviation
