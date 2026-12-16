# Time: O(k * (m + n)^2)
# Space: O(m + n)
# Topic: Greedy, Monotonic Stack


class Solution:
    def maxNumber(self, nums1: list[int], nums2: list[int], k: int) -> list[int]:
        def best_subsequence(nums: list[int], size: int) -> list[int]:
            drop = len(nums) - size
            stack = []
            for x in nums:
                while drop and stack and stack[-1] < x:
                    stack.pop()
                    drop -= 1
                stack.append(x)
            return stack[:size]

        def merge(a: list[int], b: list[int]) -> list[int]:
            out = []
            i = j = 0
            while i < len(a) or j < len(b):
                # Ties are broken by the remaining suffix, not just the current digit.
                if a[i:] > b[j:]:
                    out.append(a[i])
                    i += 1
                else:
                    out.append(b[j])
                    j += 1
            return out

        best = []
        for take in range(max(0, k - len(nums2)), min(k, len(nums1)) + 1):
            candidate = merge(best_subsequence(nums1, take), best_subsequence(nums2, k - take))
            best = max(best, candidate)
        return best
