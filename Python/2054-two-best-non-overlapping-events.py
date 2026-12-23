# Time: O(n log n)
# Space: O(n)
# Topic: Sorting, Two Pointers
class Solution:
    def maxTwoEvents(self, events: list[list[int]]) -> int:
        by_end = sorted(events, key=lambda event: event[1])
        best = best_finished = finished = 0
        for start, _, value in sorted(events):
            # Ends are inclusive, so the earlier event must end strictly before start.
            while by_end[finished][1] < start:
                best_finished = max(best_finished, by_end[finished][2])
                finished += 1
            best = max(best, best_finished + value)
        return best
