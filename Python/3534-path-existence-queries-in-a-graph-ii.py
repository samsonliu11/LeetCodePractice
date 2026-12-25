# Time: O((n + q) log n)
# Space: O(n log n + q)
# Topic: Binary Search, Greedy, Sorting, Graph
class Solution:
    def pathExistenceQueries(
        self, n: int, nums: list[int], maxDiff: int, queries: list[list[int]]
    ) -> list[int]:
        order = sorted(range(n), key=nums.__getitem__)
        position = [0] * n
        for place, node in enumerate(order):
            position[node] = place
        # jumps[k][p]: farthest sorted position within 2^k steps of p.
        jump, end = [0] * n, n - 1
        for p in range(n - 1, -1, -1):
            while nums[order[end]] - nums[order[p]] > maxDiff:
                end -= 1
            jump[p] = end
        jumps = [jump]
        for _ in range(n.bit_length() - 1):
            jump = [jump[p] for p in jump]
            jumps.append(jump)
        jumps.reverse()
        answer = []
        for u, v in queries:
            here, goal = sorted((position[u], position[v]))
            if here == goal:
                answer.append(0)
                continue
            steps = 0
            # Take every power of two that still stops short of the goal.
            for jump in jumps:
                steps *= 2
                if jump[here] < goal:
                    here = jump[here]
                    steps += 1
            answer.append(steps + 1 if jumps[-1][here] >= goal else -1)
        return answer
