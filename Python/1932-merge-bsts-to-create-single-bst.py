# Time: O(n)
# Space: O(n)
# Topic: Tree, Binary Search Tree, Hash Table
class Solution:
    def canMerge(self, trees: list[TreeNode]) -> TreeNode | None:
        roots = {tree.val: tree for tree in trees}
        leaves = {child.val for tree in trees for child in (tree.left, tree.right) if child}
        candidates = [tree for tree in trees if tree.val not in leaves]
        # Every other root must be absorbed by some leaf.
        if len(candidates) != 1:
            return None
        merged = candidates[0]
        del roots[merged.val]
        pending = [(merged, 0, float("inf"))]
        while pending:
            node, low, high = pending.pop()
            if not low < node.val < high:
                return None
            if not node.left and not node.right:
                # Each root is consumed once, so even malformed inputs terminate.
                tree = roots.pop(node.val, None)
                if tree:
                    node.left, node.right = tree.left, tree.right
            if node.left:
                pending.append((node.left, low, node.val))
            if node.right:
                pending.append((node.right, node.val, high))
        # Leftover trees form cycles that never connect to the candidate.
        return None if roots else merged
