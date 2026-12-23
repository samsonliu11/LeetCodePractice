# Time: O(n log k)
# Space: O(k)
# Topic: Heap, Selection
from heapq import heapify, heapreplace
from itertools import islice


class Solution:
    def findKthLargest(self, nums: list[int], k: int) -> int:
        largest = nums[:k]
        heapify(largest)
        for num in islice(nums, k, None):
            if num > largest[0]:
                heapreplace(largest, num)
        return largest[0]
