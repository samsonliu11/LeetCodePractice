# Time: O(n + q * sqrt(n))
# Space: O(n)
# Topic: Sqrt Decomposition, Binary Search, Counting
from bisect import bisect_left, bisect_right


class Solution:
    def countOfPeaks(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        n = len(nums)

        def is_peak(i):
            return 0 < i < n - 1 and nums[i - 1] < nums[i] > nums[i + 1]

        peaks = [i for i in range(n) if is_peak(i)]
        # weight[k] = k * (k - previous peak) for each peak k, the first using previous = 0.
        weight, block = [0] * n, [0] * ((n >> 8) + 1)

        def add(i, amount):
            weight[i] += amount
            block[i >> 8] += amount

        def total(low, high):
            # Sum over [low, high): whole blocks of 256 plus two partial ones.
            first, last = (low + 255) >> 8, high >> 8
            if first >= last:
                return sum(weight[low:high])
            return sum(weight[low:first << 8]) + sum(block[first:last]) + sum(weight[last << 8:high])

        previous = 0
        for k in peaks:
            add(k, k * (k - previous))
            previous = k

        def toggle(k):
            i = bisect_left(peaks, k)
            present = i < len(peaks) and peaks[i] == k
            if present:
                peaks.pop(i)
            before = peaks[i - 1] if i else 0
            sign = -1 if present else 1
            add(k, sign * k * (k - before))
            if i < len(peaks):
                # The next peak now measures its distance from k instead of before, or back.
                add(peaks[i], -sign * peaks[i] * (k - before))
            if not present:
                peaks.insert(i, k)

        answer = []
        for kind, a, b in queries:
            if kind == 2:
                old = [is_peak(i) for i in (a - 1, a, a + 1)]
                nums[a] = b
                for i, was in zip((a - 1, a, a + 1), old):
                    if is_peak(i) != was:
                        toggle(i)
                continue
            low, high = bisect_right(peaks, a), bisect_left(peaks, b) - 1
            if low > high:
                answer.append(0)
                continue
            # Each subarray is counted at its first inner peak k: (k - previous) * (b - k) of them.
            first, last = peaks[low], peaks[high]
            weighted = total(first + 1, last + 1) + first * (first - a)
            answer.append(b * (last - a) - weighted)
        return answer
