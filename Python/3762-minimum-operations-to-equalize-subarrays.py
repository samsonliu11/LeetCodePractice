# Time: O((n + q) log n)
# Space: O(n log n)
# Topic: Binary Search, Prefix Sum, Sorting, Divide and Conquer
class Solution:
    def minOperations(self, nums: list[int], k: int, queries: list[list[int]]) -> list[int]:
        n = len(nums)
        # same[i]: start of the longest run ending at i with equal remainders.
        same = [0] * n
        for i in range(1, n):
            same[i] = same[i - 1] if (nums[i] - nums[i - 1]) % k == 0 else i
        total = [0]
        for x in nums:
            total.append(total[-1] + x)
        values = sorted(set(nums))
        rank = {x: i for i, x in enumerate(values)}
        # Wavelet matrix: every level stably moves the ranks with a zero bit to the front.
        levels, row = [], [rank[x] for x in nums]
        for bit in reversed(range((len(values) - 1).bit_length())):
            zeros, sums, count, amount = [0], [0], 0, 0
            for r in row:
                if not r >> bit & 1:
                    count += 1
                    amount += values[r]
                zeros.append(count)
                sums.append(amount)
            levels.append((bit, zeros, sums))
            row = [r for r in row if not r >> bit & 1] + [r for r in row if r >> bit & 1]
        answer = []
        for left, right in queries:
            if same[right] > left:
                answer.append(-1)
                continue
            size, whole = right - left + 1, total[right + 1] - total[left]
            half = need = size // 2
            low, high, median, lower = left, right + 1, 0, 0
            # Find the element of index half, summing the smaller ones that are passed by.
            for bit, zeros, sums in levels:
                a, b = zeros[low], zeros[high]
                if need < b - a:
                    low, high = a, b
                else:
                    need -= b - a
                    lower += sums[high] - sums[low]
                    low += zeros[-1] - a
                    high += zeros[-1] - b
                    median |= 1 << bit
            median = values[median]
            lower += need * median
            answer.append((whole - 2 * lower - (size - 2 * half) * median) // k)
        return answer
