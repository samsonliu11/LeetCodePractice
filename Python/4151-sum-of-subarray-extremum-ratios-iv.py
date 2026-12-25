# Time: O((n + v log v) a(n)) for values up to v
# Space: O(n + v log v)
# Topic: Union Find, Monotonic Stack, Number Theory, Counting
class Solution:
    def extremumRatioSum(self, nums: list[int]) -> int:
        n, top = len(nums), max(nums)
        # Nearest smaller elements around each position.
        low, high, stack = [-1] * n, [n] * n, []
        for i, x in enumerate(nums):
            while stack and nums[stack[-1]] > x:
                high[stack.pop()] = i
            if stack:
                low[i] = stack[-1]
            stack.append(i)
        place = {x: i for i, x in enumerate(nums)}
        asked = [[] for _ in range(top + 1)]
        total = 0
        for i, x in enumerate(nums):
            # Every subarray with minimum x has a ratio of at least 1.
            total += (i - low[i]) * (high[i] - i)
            for threshold in range(2 * x, top + 1, x):
                asked[threshold].append(i)
        # left, right: nearest elements that still reach the threshold, positions shifted by one.
        left, right = list(range(n + 2)), list(range(n + 2))
        for threshold in range(1, top + 1):
            for i in asked[threshold]:
                a = i + 1
                while left[a] != a:
                    left[a] = a = left[left[a]]
                b = i + 1
                while right[b] != b:
                    right[b] = b = right[right[b]]
                a, b = max(a - 1, low[i]), min(b - 1, high[i])
                # Without such an element the ratio stays below threshold / x.
                total += (i - low[i]) * (high[i] - i) - (i - a) * (b - i)
            if threshold in place:
                i = place[threshold] + 1
                left[i], right[i] = i - 1, i + 1
        return total
