# Time: O(a * n + a log k) for alphabet size a
# Space: O(n)
# Topic: Combinatorics, Counting, String, Greedy
from collections import Counter


class Solution:
    def smallestPalindrome(self, s: str, k: int) -> str:
        half = len(s) // 2
        count = Counter(s[:half])
        letters = sorted(count)

        def arrangements():
            # Multinomial coefficient, cut off as soon as it reaches k.
            total, placed = 1, 0
            for copies in count.values():
                small = min(copies, placed)
                placed += copies
                ways = 1
                for i in range(1, small + 1):
                    ways = ways * (placed - i + 1) // i
                    if total * ways >= k:
                        return k
                total *= ways
            return total

        if arrangements() < k:
            return ""
        chosen = []
        for _ in range(half):
            for c in letters:
                if not count[c]:
                    continue
                count[c] -= 1
                ways = arrangements()
                if ways >= k:
                    chosen.append(c)
                    break
                # Skip every arrangement that starts with this letter.
                k -= ways
                count[c] += 1
        left = "".join(chosen)
        return left + s[half:len(s) - half] + left[::-1]
