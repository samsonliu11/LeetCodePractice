# Time: O(n^2 log k)
# Space: O(n)
# Topic: Heap, Sorting, Sliding Window, Greedy
from heapq import heappush, heappushpop
from itertools import accumulate


class Solution:
    def maxSum(self, nums: list[int], k: int) -> int:
        n = len(nums)
        order = sorted(range(n), key=lambda i: -nums[i])
        best, top, chosen = -float("inf"), 0, [0] * n
        for size, index in enumerate(order, 1):
            # The size largest values fit a window that already holds all but k of them.
            top += nums[index]
            chosen[index] = 1
            if top > best:
                held = [0, *accumulate(chosen)]
                if size <= k or max(map(int.__sub__, held[size:], held)) >= size - k:
                    best = top
        before, before_sum = [], 0
        for left in range(n - k + 1 if k <= n - k else 0):
            # large: sums of the k largest values outside nums[left..right], from the right end down.
            heap, total, large = before[:], before_sum, []
            for x in reversed(nums[left:]):
                large.append(total if len(heap) == k else None)
                if len(heap) < k:
                    heappush(heap, x)
                    total += x
                else:
                    total += x - heappushpop(heap, x)
            # Then grow the window, tracking its sum without its k smallest values.
            heap, kept = [], 0
            for x in nums[left:]:
                outside = large.pop()
                if len(heap) < k:
                    heappush(heap, -x)
                    if len(heap) < k:
                        continue
                else:
                    kept -= heappushpop(heap, -x)
                if outside is not None and kept + outside > best:
                    best = kept + outside
            if left < n:
                x = nums[left]
                if len(before) < k:
                    heappush(before, x)
                    before_sum += x
                else:
                    before_sum += x - heappushpop(before, x)
        return best
