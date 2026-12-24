import unittest

from helpers import TreeNode, load_solution, rng, timed

module = load_solution("1932-merge-bsts-to-create-single-bst.py")
solve = module.Solution().canMerge


def make(shapes):
    return [TreeNode(value, TreeNode(left) if left else None, TreeNode(right) if right else None) for value, left, right in shapes]


def freeze(node):
    return node and (node.val, freeze(node.left), freeze(node.right))


def brute(trees):
    """Performs every possible sequence of merges on immutable trees."""
    def attach(node, other):
        if node is None:
            return
        value, left, right = node
        if left is None and right is None:
            if value == other[0]:
                yield other
            return
        for merged in attach(left, other):
            yield value, merged, right
        for merged in attach(right, other):
            yield value, left, merged

    def inorder(node):
        return inorder(node[1]) + [node[0]] + inorder(node[2]) if node else []

    seen, pending = set(), [frozenset(trees)]
    while pending:
        state = pending.pop()
        if len(state) == 1:
            values = inorder(next(iter(state)))
            if all(a < b for a, b in zip(values, values[1:])):
                return next(iter(state))
        for target in state:
            for other in state - {target}:
                for merged in attach(target, other):
                    after = state - {target, other} | {merged}
                    if after not in seen:
                        seen.add(after)
                        pending.append(after)
    return None


class MergeBstsToCreateSingleBstTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(freeze(solve(make([(2, 1, 0), (3, 2, 5), (5, 4, 0)]))),
                         (3, (2, (1, None, None), None), (5, (4, None, None), None)))
        self.assertIsNone(solve(make([(5, 3, 8), (3, 2, 6)])))
        self.assertIsNone(solve(make([(5, 4, 0), (3, 0, 0)])))
        self.assertEqual(freeze(solve(make([(7, 0, 0)]))), (7, None, None))

    def test_random(self):
        random = rng()

        def split(values, shapes):
            """Cuts a random search tree into its one-level pieces."""
            if not values:
                return 0
            i = random.randrange(len(values))
            left, right = split(values[:i], shapes), split(values[i + 1:], shapes)
            if left or right:
                shapes.append((values[i], left, right))
            return values[i]
        found = 0
        for _ in range(1500):
            shapes = []
            root = split(sorted(random.sample(range(1, 12), random.randint(1, 6))), shapes)
            shapes = shapes or [(root, 0, 0)]
            if random.random() < 0.5:
                value, left, right = shapes.pop(random.randrange(len(shapes)))
                left, right = left and random.randint(1, value - 1), right and random.randint(value + 1, 13)
                shapes.append((value, left, right))
            random.shuffle(shapes)
            expected = brute([freeze(tree) for tree in make(shapes)])
            found += expected is not None
            self.assertEqual(freeze(solve(make(shapes))), expected, shapes)
        self.assertGreater(found, 700)

    def test_large(self):
        n = 50000
        result, seconds = timed(solve, make([(value, value - 1, 0) for value in range(n, 1, -1)]))
        self.assertLess(seconds, 2)
        length = 0
        while result:
            result.left, result = None, result.left
            length += 1
        self.assertEqual(length, n)


if __name__ == "__main__":
    unittest.main()
