# Time: O(d * s) for d digits and digit sum bound s, times 10
# Space: O(s)
# Topic: Digit DP, Dynamic Programming, String
class Solution:
    def count(self, num1: str, num2: str, min_sum: int, max_sum: int) -> int:
        size = len(num2)
        # free[k][s]: strings of k digits with digit sum s.
        free = [[1]]
        for _ in range(size):
            last = free[-1] + [0] * 9
            free.append([sum(last[max(0, s - 9):s + 1]) for s in range(len(last))])

        def below(x):
            # Good numbers smaller than x.
            total = spent = 0
            for i, c in enumerate(x):
                rest = free[len(x) - 1 - i]
                for digit in range(int(c)):
                    low, high = min_sum - spent - digit, max_sum - spent - digit
                    if high >= 0:
                        total += sum(rest[max(low, 0):high + 1])
                spent += int(c)
            return total

        last = min_sum <= sum(map(int, num2)) <= max_sum
        return (below(num2) + last - below(num1)) % (10**9 + 7)
