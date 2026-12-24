# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, String
class Solution:
    def numberOfCombinations(self, num: str) -> int:
        mod = 10**9 + 7
        n = len(num)
        digits = list(map(int, num))
        # ways[i]: splits of num[i:] whose first number has at least `length` digits.
        ways = [0] * n + [1]
        for length in range(n, 0, -1):
            longer = ways[:]
            # Starts too late for a second number of this length only need a longer or empty rest.
            late = max(0, n - 2 * length + 1)
            ways[late:n - length + 1] = [
                (own + rest) % mod if digit else 0
                for own, rest, digit in zip(longer[late:], longer[late + length:], digits[late:])
            ]
            if not late:
                continue
            # differs is the nearest index >= start where num and its shift by `length` disagree.
            differs, ascends = n, False
            for i in range(late, n - length):
                if digits[i] != digits[i + length]:
                    differs, ascends = i, digits[i] < digits[i + length]
                    break
            for start in range(late - 1, -1, -1):
                digit, other = digits[start], digits[start + length]
                if digit != other:
                    differs, ascends = start, digit < other
                if digit:
                    # An equally long successor counts only if it is not smaller than this number.
                    rest = ways if ascends or differs >= start + length else longer
                    ways[start] = (longer[start] + rest[start + length]) % mod
        return ways[0]
