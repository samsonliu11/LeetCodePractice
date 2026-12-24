# Time: O(n + m) for m queries
# Space: O(n)
# Topic: Tree, Breadth-First Search
class Solution:
    def treeQueries(self, root: TreeNode | None, queries: list[int]) -> list[int]:
        levels = [[root]]
        while levels[-1]:
            levels.append([child for node in levels[-1] for child in (node.left, node.right) if child])
        levels.pop()

        # deepest[v] is the depth reached by the subtree of v; removing v leaves the best rival on its level.
        deepest = [0] * (sum(map(len, levels)) + 1)
        remaining = deepest[:]
        for depth in range(len(levels) - 1, -1, -1):
            first = second = depth - 1
            winner = None
            for node in levels[depth]:
                reach = depth
                for child in (node.left, node.right):
                    if child and deepest[child.val] > reach:
                        reach = deepest[child.val]
                deepest[node.val] = reach
                if reach > first:
                    first, second, winner = reach, first, node
                elif reach > second:
                    second = reach
            for node in levels[depth]:
                remaining[node.val] = first
            remaining[winner.val] = second
        return [remaining[value] for value in queries]
