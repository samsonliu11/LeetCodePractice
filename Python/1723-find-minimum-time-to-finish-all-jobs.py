# Time: O(k^n) worst case, pruned by load symmetry and bounds
# Space: O(n + k)
# Topic: Backtracking, Branch and Bound
class Solution:
    def minimumTimeRequired(self, jobs: list[int], k: int) -> int:
        jobs = sorted(jobs, reverse=True)
        floor = max(jobs[0], -(-sum(jobs) // k))
        loads = [0] * k
        # Largest-first greedy assignment gives the initial upper bound.
        for job in jobs:
            loads[loads.index(min(loads))] += job
        best = max(loads)
        loads = [0] * k

        def assign(i: int) -> None:
            nonlocal best
            if i == len(jobs):
                best = max(loads)
                return
            tried = set()
            for worker in range(k):
                load = loads[worker]
                # Workers with equal loads are interchangeable.
                if load in tried or load + jobs[i] >= best:
                    continue
                tried.add(load)
                loads[worker] += jobs[i]
                assign(i + 1)
                loads[worker] = load
                if best == floor:
                    return

        if best > floor:
            assign(0)
        return best
