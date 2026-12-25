# Time: O(n + m)
# Space: O(n + m)
# Topic: Tree, Topological Sort, Graph
class Solution:
    def minimumDiameterAfterMerge(self, edges1: list[list[int]], edges2: list[list[int]]) -> int:
        def diameter(edges):
            left = len(edges) + 1
            degree, links = [0] * left, [0] * left
            for a, b in edges:
                degree[a] += 1
                degree[b] += 1
                links[a] ^= b
                links[b] ^= a
            # links[v] is the xor of the remaining neighbours: for a leaf, the only one.
            leaves = [v for v in range(left) if degree[v] == 1]
            rounds = 0
            while left > 2:
                left -= len(leaves)
                rounds += 1
                following = []
                for v in leaves:
                    u = links[v]
                    links[u] ^= v
                    degree[u] -= 1
                    if degree[u] == 1:
                        following.append(u)
                leaves = following
            # Every peeling shortens the longest paths by two edges down to the centre.
            return 2 * rounds + left - 1

        first, second = diameter(edges1), diameter(edges2)
        # Joining the centres is best; the crossing path spans both radii and the new edge.
        return max(first, second, (first + 1) // 2 + (second + 1) // 2 + 1)
