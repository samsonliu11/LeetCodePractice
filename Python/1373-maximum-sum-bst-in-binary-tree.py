# Time: O(n)
# Space: O(n)
# Topic: Tree, Binary Search Tree, Dynamic Programming
class Solution:
    def maxSumBST(self, root: TreeNode | None) -> int:
        order = [root]
        for node in order:
            order.extend(child for child in (node.left, node.right) if child)
        infinity = float("inf")
        # Each subtree reports (minimum, maximum, sum), or None when it is not a search tree.
        summary = {None: (infinity, -infinity, 0)}
        best = 0
        for node in reversed(order):
            left, right = summary.pop(node.left) if node.left else summary[None], \
                summary.pop(node.right) if node.right else summary[None]
            summary[node] = None
            if left and right and left[1] < node.val < right[0]:
                total = left[2] + node.val + right[2]
                summary[node] = (min(left[0], node.val), max(right[1], node.val), total)
                best = max(best, total)
        return best
