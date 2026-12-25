# Time: O(n)
# Space: O(1)
# Topic: Math, Greedy, Counting
class Solution:
    def minOperations(self, s: str, k: int) -> int:
        n, zeros = len(s), s.count("0")
        if not zeros:
            return 0
        best = -1
        for parity in (0, 1):
            # t rounds flip t * k characters: zeros an odd number of times, ones an even number.
            if (parity * k - zeros) % 2:
                continue
            # Characters whose wanted flip parity differs from that of t stay untouched at least once.
            idle = n - zeros if parity else zeros
            if n == k and idle:
                continue
            rounds = (zeros + k - 1) // k
            if idle:
                rounds = max(rounds, (idle + n - k - 1) // (n - k))
            rounds += (rounds - parity) % 2
            if best < 0 or rounds < best:
                best = rounds
        return best
