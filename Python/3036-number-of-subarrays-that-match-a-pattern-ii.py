# Time: O(n + m)
# Space: O(n + m)
# Topic: String Matching, Arrays
class Solution:
    def countMatchingSubarrays(self, nums: list[int], pattern: list[int]) -> int:
        m = len(pattern)
        # border[i]: length of the longest proper border of the first i signs.
        border, matched = [0, 0], 0
        for sign in pattern[1:]:
            while matched and pattern[matched] != sign:
                matched = border[matched]
            matched += pattern[matched] == sign
            border.append(matched)
        # A sentinel sign ends every full match.
        pattern = pattern + [None]
        total = matched = 0
        for a, b in zip(nums, nums[1:]):
            sign = (b > a) - (b < a)
            while matched and pattern[matched] != sign:
                matched = border[matched]
            if pattern[matched] == sign:
                matched += 1
                if matched == m:
                    total += 1
        return total
