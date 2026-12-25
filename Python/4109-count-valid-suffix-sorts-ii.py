# Time: O(n + m)
# Space: O(n + m)
# Topic: String Matching, Sliding Window, Counting
class Solution:
    def countSuffix(self, nums: list[int], target: list[int]) -> list[int]:
        n, m = len(nums), len(target)
        text = nums + [0] + target
        # Z-function: agree[i] is the common prefix length of nums and text[i:].
        agree, left, right = [0] * len(text), 0, 0
        for i in range(1, len(text)):
            length = min(right - i, agree[i - left]) if i < right else 0
            while i + length < len(text) and text[length] == text[i + length]:
                length += 1
            agree[i] = length
            if i + length > right:
                left, right = i, i + length
        # surplus[x]: copies of x in nums minus copies in the window; unequal counts nonzero ones.
        surplus = {}
        for x in nums:
            surplus[x] = surplus.get(x, 0) + 1
        unequal, run, answer = len(surplus), 0, []

        def change(x, by):
            nonlocal unequal
            before = surplus.get(x, 0)
            surplus[x] = before + by
            unequal += (before + by != 0) - (before != 0)

        for end, x in enumerate(target):
            change(x, -1)
            if end >= n:
                change(target[end - n], 1)
            if end and x > target[end - 1]:
                run = end
            start = end - n + 1
            if start < 0:
                continue
            # Valid i: from the final non-increasing run up to the common prefix length.
            low, high = max(run - start, 0), min(agree[n + 1 + start], n - 1)
            answer.append(max(high - low + 1, 0) if not unequal else 0)
        return answer
