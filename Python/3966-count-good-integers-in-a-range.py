# Time: O(d) for d digits, with constant factors for the digit base
# Space: O(d)
# Topic: Digit DP, Dynamic Programming, Math
class Solution:
    def goodIntegers(self, l: int, r: int, k: int) -> int:
        # after[p][d]: good ways to append p digits behind digit d.
        after = [[1] * 10]
        for _ in range(len(str(r))):
            last = after[-1]
            after.append([sum(last[max(0, d - k):d + k + 1]) for d in range(10)])

        def below(x):
            digits = list(map(int, str(x)))
            total = sum(sum(after[size - 1][1:]) for size in range(1, len(digits)))
            low, high = 1, 10
            for places, digit in zip(range(len(digits) - 1, -1, -1), digits):
                # A smaller digit here frees all places behind it.
                total += sum(after[places][low:max(low, min(high, digit))])
                if not low <= digit < high:
                    break
                low, high = max(0, digit - k), digit + k + 1
            return total

        return below(r + 1) - below(l)
