# Time: O(n log n)
# Space: O(n)
# Topic: Greedy, Sorting
class Solution:
    def minimumEffort(self, tasks: list[list[int]]) -> int:
        energy = 0
        # Built from the last task backwards; the one that locks up the least runs last.
        for actual, minimum in sorted(tasks, key=lambda task: task[1] - task[0]):
            energy = max(energy + actual, minimum)
        return energy
