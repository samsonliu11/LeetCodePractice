import unittest

from helpers import TreeNode, load_solution, rng, timed

module = load_solution("1373-maximum-sum-bst-in-binary-tree.py")
solve = module.Solution().maxSumBST


def build(level):
    nodes = [None if value is None else TreeNode(value) for value in level]
    children = iter(nodes[1:])
    for node in nodes:
        if node:
            node.left, node.right = next(children, None), next(children, None)
    return nodes[0]


def inorder(node):
    return inorder(node.left) + [node.val] + inorder(node.right) if node else []


def brute(node):
    if node is None:
        return 0
    values = inorder(node)
    own = sum(values) if all(a < b for a, b in zip(values, values[1:])) else 0
    return max(own, brute(node.left), brute(node.right))


class MaximumSumBstInBinaryTreeTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(build([1, 4, 3, 2, 4, 2, 5, None, None, None, None, None, None, 4, 6])), 20)
        self.assertEqual(solve(build([4, 3, None, 1, 2])), 2)
        self.assertEqual(solve(build([-4, -2, -5])), 0)

    def test_random(self):
        random = rng()

        def make(size, low, high):
            """Mostly ordered trees, so that large valid subtrees are common."""
            if size == 0:
                return None
            value = random.randint(low, high)
            left = random.randint(0, size - 1)
            if random.random() < 0.1:
                low, high = -9, 9
            return TreeNode(value, make(left, low, max(low, value - 1)), make(size - 1 - left, min(high, value + 1), high))
        for _ in range(3000):
            root = make(random.randint(1, 12), -9, 9)
            self.assertEqual(solve(root), brute(root))

    def test_large(self):
        root = None
        for value in range(1, 40001):
            root = TreeNode(value, root)
        result, seconds = timed(solve, root)
        self.assertEqual(result, 40000 * 40001 // 2)
        self.assertLess(seconds, 1)
        while root:
            root.left, root = None, root.left


if __name__ == "__main__":
    unittest.main()
