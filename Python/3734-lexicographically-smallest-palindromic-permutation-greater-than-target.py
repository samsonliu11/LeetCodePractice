# Time: O(a * n) for alphabet size a
# Space: O(n)
# Topic: Greedy, Counting, Palindrome, String
from collections import Counter


class Solution:
    def lexPalindromicPermutation(self, s: str, target: str) -> str:
        n, count = len(s), Counter(s)
        odd = [c for c in count if count[c] % 2]
        if len(odd) > 1:
            return ""
        half = n // 2
        left = Counter({c: copies // 2 for c, copies in count.items()})

        def build(prefix, rest):
            side = prefix + "".join(c * rest[c] for c in sorted(rest))
            return side + "".join(odd) + side[::-1]

        # rests[i]: letters left after spending target[:i], while that is possible.
        rests = [left]
        for c in target[:half]:
            if not rests[-1][c]:
                break
            rest = rests[-1].copy()
            rest[c] -= 1
            rests.append(rest)
        if len(rests) == half + 1:
            whole = build(target[:half], rests[-1])
            if whole > target:
                return whole
        # The longest shared prefix followed by the least larger letter is smallest.
        for i in range(min(len(rests), half) - 1, -1, -1):
            larger = [c for c in rests[i] if rests[i][c] and c > target[i]]
            if larger:
                c = min(larger)
                rests[i][c] -= 1
                return build(target[:i] + c, rests[i])
        return ""
