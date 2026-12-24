import unittest

from helpers import TreeNode, load_solution, rng, timed

module = load_solution("2458-height-of-binary-tree-after-subtree-removal-queries.py")
solve = module.Solution().treeQueries


def build(level):
    nodes = [None if value is None else TreeNode(value) for value in level]
    children = iter(nodes[1:])
    for node in nodes:
        if node:
            node.left, node.right = next(children, None), next(children, None)
    return nodes[0]


def brute(root, queries):
    def height(node, removed):
        if node is None or node.val == removed:
            return -1
        return 1 + max(height(node.left, removed), height(node.right, removed))
    return [height(root, value) for value in queries]


class HeightOfBinaryTreeAfterSubtreeRemovalQueriesTest(unittest.TestCase):
    def test_examples(self):
        root = build([1, 3, 4, 2, None, 6, 5, None, None, None, None, None, 7])
        self.assertEqual(solve(root, [4]), [2])
        self.assertEqual(solve(build([5, 8, 9, 2, 1, 3, 7, 4, 6]), [3, 2, 4, 8]), [3, 2, 3, 2])

    def test_random(self):
        random = rng()
        for _ in range(1500):
            n = random.randint(2, 14)
            values = random.sample(range(1, n + 1), n)
            root = TreeNode(values[0])
            slots = [(root, "left"), (root, "right")]
            for value in values[1:]:
                parent, side = slots.pop(random.randrange(len(slots)))
                node = TreeNode(value)
                setattr(parent, side, node)
                slots += [(node, "left"), (node, "right")]
            queries = [value for value in range(1, n + 1) if value != root.val]
            self.assertEqual(solve(root, queries), brute(root, queries))

    def test_large(self):
        n = 100000
        root = tail = TreeNode(1)
        for value in range(2, n + 1):
            node = TreeNode(value)
            setattr(tail, "left" if value % 2 else "right", node)
            tail = node
        result, seconds = timed(solve, root, list(range(n, n - 10000, -1)))
        self.assertEqual(result, list(range(n - 2, n - 10002, -1)))
        self.assertLess(seconds, 2)
        # Unlink iteratively so that deallocation never recurses down the chain.
        while root:
            root.left, root.right, root = None, None, root.left or root.right


if __name__ == "__main__":
    unittest.main()
