# Time: O(n log s) for the largest subarray sum s
# Space: O(n)
# Topic: Dynamic Programming, Monotonic Queue, Binary Search, Prefix Sum
from collections import deque
from itertools import accumulate


class Solution:
    def maximumSum(self, nums: list[int], m: int, l: int, r: int) -> int:
        n = len(nums)
        # Sums are scaled by scale and each subarray costs one, so ties prefer fewer subarrays.
        scale = n + 1
        sums = [x * scale for x in accumulate(nums, initial=0)]

        def solve(charge, single=False):
            # Best result with a charge per subarray; single allows exactly one.
            best, queue = [0], deque()
            top = float("-inf")
            for i in range(1, n + 1):
                now = best[-1]
                if i >= l:
                    j = i - l
                    value = best[j] - sums[j]
                    while queue and queue[-1][0] <= value:
                        queue.pop()
                    queue.append((value, j))
                    if queue[0][1] < i - r:
                        queue.popleft()
                    ended = queue[0][0] + sums[i] - charge
                    if ended > top:
                        top = ended
                    if ended > now and not single:
                        now = ended
                best.append(now)
            return top if single else best[-1]

        largest = solve(0, single=True) // scale
        if largest <= 0:
            return largest
        # Least fee whose best choice has at most m subarrays.
        low, high = 0, largest
        while low < high:
            fee = (low + high) // 2
            if -solve(fee * scale + 1) % scale <= m:
                high = fee
            else:
                low = fee + 1
        return -(-solve(low * scale + 1) // scale) + low * m
