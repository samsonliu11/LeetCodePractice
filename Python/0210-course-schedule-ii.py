# Time: O(V + E)
# Space: O(V + E)
# Topic: Graph, Topological Sort
class Solution:
    def findOrder(self, numCourses: int, prerequisites: list[list[int]]) -> list[int]:
        unlocks = [[] for _ in range(numCourses)]
        missing = [0] * numCourses
        for course, required in prerequisites:
            unlocks[required].append(course)
            missing[course] += 1
        order = [course for course in range(numCourses) if missing[course] == 0]
        # The list doubles as the queue; courses on a cycle never enter it.
        for course in order:
            for unlocked in unlocks[course]:
                missing[unlocked] -= 1
                if missing[unlocked] == 0:
                    order.append(unlocked)
        return order if len(order) == numCourses else []
