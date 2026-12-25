# Time: O(n)
# Space: O(n)
# Topic: Hash Table, Counting
class Solution:
    def maxEqualFreq(self, nums: list[int]) -> int:
        count = [0] * (max(nums) + 1)
        # sharing[f]: how many numbers currently occur exactly f times.
        sharing = [0] * (len(nums) + 2)
        top = longest = 0
        for length, num in enumerate(nums, 1):
            sharing[count[num]] -= 1
            count[num] += 1
            sharing[count[num]] += 1
            top = max(top, count[num])
            # Remove any single, the lone extra number, or one copy of the most frequent number.
            if (top == 1 or top * sharing[top] == length - 1
                    or sharing[top] == 1 and (top - 1) * sharing[top - 1] + top == length):
                longest = length
        return longest
