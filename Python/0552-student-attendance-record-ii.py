# Time: O(n)
# Space: O(1)
# Topic: Dynamic Programming, State Machine, Counting
class Solution:
    def checkRecord(self, n: int) -> int:
        mod = 10**9 + 7
        # Records by trailing late days (0, 1, 2), without and with one absence.
        p0, p1, p2 = 1, 0, 0
        a0, a1, a2 = 0, 0, 0
        for _ in range(n):
            present = p0 + p1 + p2
            # The absence itself also ends any run of late days.
            a0, a1, a2 = (a0 + a1 + a2 + present) % mod, a0, a1
            p0, p1, p2 = present % mod, p0, p1
        return (p0 + p1 + p2 + a0 + a1 + a2) % mod
