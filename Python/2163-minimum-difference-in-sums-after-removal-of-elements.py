# Time: O(n log n)
# Space: O(n)
# Topic: Heap, Prefix Sum
from heapq import heapify, heappushpop


class Solution:
    def minimumDifference(self, nums: list[int]) -> int:
        n = len(nums) // 3
        # smallest[i]: least sum of n elements among the first n + i.
        kept = [-num for num in nums[:n]]
        heapify(kept)
        smallest = [-sum(kept)]
        for num in nums[n:2 * n]:
            smallest.append(smallest[-1] + num + heappushpop(kept, -num))

        # Scan the boundary back while keeping the n largest elements on its right.
        kept = nums[2 * n:]
        heapify(kept)
        largest = sum(kept)
        best = smallest[n] - largest
        for i in range(n - 1, -1, -1):
            num = nums[n + i]
            largest += num - heappushpop(kept, num)
            best = min(best, smallest[i] - largest)
        return best
