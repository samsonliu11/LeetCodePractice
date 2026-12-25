# Time: O(log finish)
# Space: O(log finish)
# Topic: Digit DP, Combinatorics, Math
class Solution:
    def numberOfPowerfulInt(self, start: int, finish: int, limit: int, s: str) -> int:
        shift, suffix = 10 ** len(s), int(s)

        def up_to(x):
            # Numbers q * shift + suffix <= x whose q has only digits within the limit.
            if x < suffix:
                return 0
            # Read the bound in base limit + 1; past an oversized digit all later digits are free.
            count, free = 0, False
            for c in str((x - suffix) // shift):
                free = free or int(c) > limit
                count = count * (limit + 1) + (limit if free else int(c))
            return count + 1

        return up_to(finish) - up_to(start - 1)
