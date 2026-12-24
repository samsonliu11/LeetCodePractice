# Time: O(n log n) construction, O(log k) per query
# Space: O(n log n)
# Topic: Tree, Binary Lifting, Design
class TreeAncestor:
    def __init__(self, n: int, parent: list[int]):
        # ancestors[j][v] is 2^j steps above v; index -1 is an extra slot that maps "none" to itself.
        self.ancestors = [[*parent, -1]]
        for _ in range(1, n.bit_length()):
            half = self.ancestors[-1]
            self.ancestors.append([half[middle] for middle in half])

    def getKthAncestor(self, node: int, k: int) -> int:
        for table in self.ancestors:
            if k & 1:
                node = table[node]
            k >>= 1
        return node
