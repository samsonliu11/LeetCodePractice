import unittest

from helpers import load_solution, rng, timed

module = load_solution("1483-kth-ancestor-of-a-tree-node.py")


class KthAncestorOfATreeNodeTest(unittest.TestCase):
    def test_example(self):
        tree = module.TreeAncestor(7, [-1, 0, 0, 1, 1, 2, 2])
        self.assertEqual([tree.getKthAncestor(3, 1), tree.getKthAncestor(5, 2), tree.getKthAncestor(6, 3)], [1, 0, -1])
        self.assertEqual(module.TreeAncestor(1, [-1]).getKthAncestor(0, 1), -1)

    def test_random(self):
        random = rng()
        for _ in range(500):
            n = random.randint(1, 17)
            # Labels are shuffled because a parent may have a larger label than its child.
            label = [0, *random.sample(range(1, n), n - 1)]
            parent = [-1] * n
            for i in range(1, n):
                parent[label[i]] = label[random.randrange(i)]
            tree = module.TreeAncestor(n, parent)
            for node in range(n):
                expected = node
                for k in range(1, n + 1):
                    expected = parent[expected] if expected >= 0 else -1
                    self.assertEqual(tree.getKthAncestor(node, k), expected)

    def test_large(self):
        n = 50000

        def run():
            tree = module.TreeAncestor(n, list(range(-1, n - 1)))
            return [tree.getKthAncestor(n - 1, k) for k in range(1, n + 1)]
        result, seconds = timed(run)
        self.assertEqual(result, list(range(n - 2, -2, -1)))
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
