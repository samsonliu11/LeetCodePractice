# Time: O(n log n + v log log v) for values up to v
# Space: O(n + v)
# Topic: Monotonic Stack, Greedy, Number Theory, Sorting
class Solution:
    def maximumScore(self, nums: list[int], k: int) -> int:
        mod, top, n = 1_000_000_007, max(nums), len(nums)
        score = [0] * (top + 1)
        for p in range(2, top + 1):
            if not score[p]:
                for multiple in range(p, top + 1, p):
                    score[multiple] += 1
        # Index i leads from the last index with at least its score to the next with a larger one.
        first, last, stack = [0] * n, [n] * n, []
        for i, x in enumerate(nums):
            while stack and score[nums[stack[-1]]] < score[x]:
                last[stack.pop()] = i
            first[i] = stack[-1] + 1 if stack else 0
            stack.append(i)
        result = 1
        for i in sorted(range(n), key=nums.__getitem__, reverse=True):
            uses = min(k, (i - first[i] + 1) * (last[i] - i))
            result = result * pow(nums[i], uses, mod) % mod
            k -= uses
            if not k:
                break
        return result
