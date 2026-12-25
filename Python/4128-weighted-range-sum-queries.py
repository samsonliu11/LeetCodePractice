# Time: O((n + q) log n)
# Space: O(n)
# Topic: Fenwick Tree, Prefix Sum, Math
class Solution:
    def rangeWeightedSum(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        n = len(nums)
        # Fenwick trees of nums[i] and (i + 1) * nums[i], built in linear time.
        plain = [0, *nums]
        scaled = [i * x for i, x in enumerate(plain)]
        for i in range(1, n + 1):
            above = i + (i & -i)
            if above <= n:
                plain[above] += plain[i]
                scaled[above] += scaled[i]
        answer = []
        for kind, a, b in queries:
            if kind == 1:
                change, nums[a] = b - nums[a], b
                i = a + 1
                moved = change * i
                while i <= n:
                    plain[i] += change
                    scaled[i] += moved
                    i += i & -i
                continue
            total = weighted = 0
            right, left = b + 1, a
            while right > left:
                total += plain[right]
                weighted += scaled[right]
                right &= right - 1
            while left > right:
                total -= plain[left]
                weighted -= scaled[left]
                left &= left - 1
            # Position i has weight i + 1 - a.
            answer.append(weighted - a * total)
        return answer
