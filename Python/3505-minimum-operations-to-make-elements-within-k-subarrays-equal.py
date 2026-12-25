# Time: O(n log n + n * k)
# Space: O(n)
# Topic: Heap (Priority Queue), Sliding Window, Median, Dynamic Programming
from heapq import heapify, heappop, heappush, heappushpop


class Solution:
    def minOperations(self, nums: list[int], x: int, k: int) -> int:
        n = len(nums)
        costs = self.window_costs(nums, x)
        # best[i]: least cost of the windows placed so far within the first i numbers.
        best = [0] * (n + 1)
        for _ in range(k):
            following, least = [float("inf")] * x, float("inf")
            for before, cost in zip(best, costs):
                if before + cost < least:
                    least = before + cost
                following.append(least)
            best = following
        return best[n]

    def window_costs(self, nums, x):
        # Pairs (value, index) make entries distinct; low holds the x // 2 smallest, negated.
        order = sorted((value, i) for i, value in enumerate(nums[:x]))
        half = x // 2
        low, high = [(-value, -i) for value, i in order[:half]], order[half:]
        heapify(low)
        in_low = [False] * len(nums)
        for _, i in order[:half]:
            in_low[i] = True
        low_sum = sum(value for value, _ in order[:half])
        total = sum(nums[:x])
        costs = []
        for start in range(len(nums) - x + 1):
            # high[0] is the median; entries left of start are stale.
            while high[0][1] < start:
                heappop(high)
            costs.append(total - 2 * low_sum + (2 * half - x) * high[0][0])
            end = start + x
            if end == len(nums):
                break
            total += nums[end] - nums[start]
            if in_low[start]:
                # The leaver sat below: the smaller of the newcomer and the median replaces it.
                value, i = heappushpop(high, (nums[end], end))
                while i <= start:
                    value, i = heappop(high)
                low_sum += value - nums[start]
                heappush(low, (-value, -i))
                in_low[i] = True
            else:
                # The leaver sat above: the larger of the newcomer and the lower part moves up.
                value, i = heappushpop(low, (-nums[end], -end))
                while -i <= start:
                    value, i = heappop(low)
                low_sum += nums[end] + value
                in_low[end], in_low[-i] = True, False
                heappush(high, (-value, -i))
        return costs
