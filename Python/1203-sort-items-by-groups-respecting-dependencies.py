# Time: O(n + m + E)
# Space: O(n + m + E)
# Topic: Graph, Topological Sort
class Solution:
    def sortItems(self, n: int, m: int, group: list[int], beforeItems: list[list[int]]) -> list[int]:
        # Each ungrouped item gets a group of its own.
        owner = [g if g >= 0 else m + item for item, g in enumerate(group)]
        item_edges = []
        group_edges = []
        for item, required in enumerate(beforeItems):
            for earlier in required:
                item_edges.append((earlier, item))
                if owner[earlier] != owner[item]:
                    group_edges.append((owner[earlier], owner[item]))

        item_order = self._topological_order(n, item_edges)
        group_order = self._topological_order(m + n, group_edges)
        if not item_order or not group_order:
            return []
        members = [[] for _ in range(m + n)]
        for item in item_order:
            members[owner[item]].append(item)
        return [item for g in group_order for item in members[g]]

    @staticmethod
    def _topological_order(size: int, edges: list[tuple[int, int]]) -> list[int]:
        successors = [[] for _ in range(size)]
        indegree = [0] * size
        for before, after in edges:
            successors[before].append(after)
            indegree[after] += 1
        order = [node for node in range(size) if indegree[node] == 0]
        for node in order:
            for successor in successors[node]:
                indegree[successor] -= 1
                if indegree[successor] == 0:
                    order.append(successor)
        return order if len(order) == size else []
