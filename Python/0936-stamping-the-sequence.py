# Time: O(m * n) for stamp length m
# Space: O(m * n)
# Topic: String, Greedy, Queue
class Solution:
    def movesToStamp(self, stamp: str, target: str) -> list[int]:
        m, n = len(stamp), len(target)
        # Work backwards: peel off a stamp whose remaining letters all agree with the target.
        wrong = [0] * (n - m + 1)
        blockers = [[] for _ in range(n)]
        for start in range(n - m + 1):
            for i in range(m):
                if stamp[i] != target[start + i]:
                    wrong[start] += 1
                    blockers[start + i].append(start)

        peeled = [start for start, count in enumerate(wrong) if count == 0]
        cleared = [False] * n
        for start in peeled:
            for i in range(start, start + m):
                if not cleared[i]:
                    cleared[i] = True
                    # A cleared cell accepts any letter from the stamps placed before.
                    for other in blockers[i]:
                        wrong[other] -= 1
                        if wrong[other] == 0:
                            peeled.append(other)
        return peeled[::-1] if all(cleared) else []
