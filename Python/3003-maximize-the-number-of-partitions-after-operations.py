# Time: O(a * n) for alphabet size a
# Space: O(n)
# Topic: Dynamic Programming, Bit Manipulation, Greedy, String
class Solution:
    def maxPartitionsAfterOperations(self, s: str, k: int) -> int:
        n = len(s)
        # ahead[i]: (position, bit) of the next copy of each letter at or after i, by position.
        order, ahead = [], [None] * (n + 1)
        ahead[n] = ()
        for i in range(n - 1, -1, -1):
            bit = 1 << ord(s[i]) - 97
            order = [(i, bit)] + [item for item in order if item[1] != bit]
            ahead[i] = tuple(order)

        def stop(i, mask):
            # First index at or after i whose letter would exceed k distinct ones.
            room = k - mask.bit_count()
            for at, bit in ahead[i]:
                if not mask & bit:
                    if not room:
                        return at
                    room -= 1
            return n

        tail = [0] * (n + 1)
        for i in range(n - 1, -1, -1):
            tail[i] = 1 + tail[stop(i, 0)]
        best, parts, mask = tail[0], 0, 0
        for i, c in enumerate(s):
            bit = 1 << ord(c) - 97
            if not mask & bit and mask.bit_count() == k:
                parts, mask = parts + 1, 0
            # Partitions if s[i] becomes a letter that is new to the part, or an old one.
            future = 0
            for _, other in ahead[i + 1]:
                future |= other
            unused = ~(mask | future) & (1 << 26) - 1
            if mask.bit_count() == k:
                # A new letter starts its own part at i.
                choices = [unused & -unused] if unused else [1 << b for b in range(26) if not mask >> b & 1]
                for letter in choices:
                    best = max(best, parts + 2 + tail[stop(i + 1, letter)])
            else:
                choices = [unused & -unused] if unused else [1 << b for b in range(26)]
                for letter in choices:
                    best = max(best, parts + 1 + tail[stop(i + 1, mask | letter)])
            mask |= bit
        return best
