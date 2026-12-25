# Time: O(log n)
# Space: O(log n)
# Topic: Dynamic Programming, Bit Manipulation
class Solution:
    def findIntegers(self, n: int) -> int:
        width = n.bit_length()
        # free[b]: strings of b bits without two adjacent ones.
        free = [1, 2]
        while len(free) <= width:
            free.append(free[-1] + free[-2])
        total = 0
        for bit in range(width - 1, -1, -1):
            if n >> bit & 1:
                # Numbers that first drop below n here have a zero at this bit.
                total += free[bit]
                if n >> bit + 1 & 1:
                    # The shared prefix itself now breaks the rule.
                    return total
        return total + 1
