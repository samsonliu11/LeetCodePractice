# Time: O(n log n)
# Space: O(n)
# Topic: Sliding Window, Heap
from heapq import heapify, heappop, heappush


class Solution:
    def medianSlidingWindow(self, nums: list[int], k: int) -> list[float]:
        # Entries are (key, index); those left of the window are deleted lazily.
        half = (k + 1) // 2
        order = sorted(range(k), key=nums.__getitem__)
        lower = [(-nums[i], i) for i in order[:half]]
        upper = [(nums[i], i) for i in order[half:]]
        heapify(lower)
        heapify(upper)
        in_lower = [False] * len(nums)
        for i in order[:half]:
            in_lower[i] = True

        def median() -> float:
            return float(-lower[0][0]) if k % 2 else (upper[0][0] - lower[0][0]) / 2

        result = [median()]
        for i in range(k, len(nums)):
            start = i - k + 1
            # balance is the live size of lower minus its target size.
            balance = -1 if in_lower[i - k] else 0
            if nums[i] <= -lower[0][0]:
                heappush(lower, (-nums[i], i))
                in_lower[i] = True
                balance += 1
            else:
                heappush(upper, (nums[i], i))
            if balance < 0:
                while upper[0][1] < start:
                    heappop(upper)
                value, index = heappop(upper)
                heappush(lower, (-value, index))
                in_lower[index] = True
            elif balance > 0:
                while lower[0][1] < start:
                    heappop(lower)
                value, index = heappop(lower)
                heappush(upper, (-value, index))
                in_lower[index] = False
            while lower[0][1] < start:
                heappop(lower)
            while upper and upper[0][1] < start:
                heappop(upper)
            result.append(median())
        return result
