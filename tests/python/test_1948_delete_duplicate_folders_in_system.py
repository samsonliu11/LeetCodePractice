import unittest

from helpers import load_solution, rng

module = load_solution("1948-delete-duplicate-folders-in-system.py")


def solve(*args):
    return sorted(module.Solution().deleteDuplicateFolder(*args))


class DeleteDuplicateFoldersInSystemTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve([['a'], ['c'], ['d'], ['a', 'b'], ['c', 'b'], ['d', 'a']]), [['d'], ['d', 'a']])
        self.assertEqual(solve([['a'], ['c'], ['a', 'b'], ['c', 'b'], ['a', 'b', 'x'], ['a', 'b', 'x', 'y'], ['w'], ['w', 'y']]), [['a'], ['a', 'b'], ['c'], ['c', 'b']])
        self.assertEqual(solve([['a', 'b'], ['c', 'd'], ['c'], ['a']]), [['a'], ['a', 'b'], ['c'], ['c', 'd']])

    def test_random(self):
        random = rng()
        for _ in range(800):
            paths = {()}
            for _ in range(random.randint(1, 12)):
                paths.add(random.choice(sorted(paths)) + (random.choice("abc"),))
            paths.discard(())

            def below(path):
                return frozenset(p[len(path):] for p in paths if len(p) > len(path) and p[:len(path)] == path)

            shapes = {p: below(p) for p in paths}
            marked = {p for p in paths if shapes[p] and sum(shapes[p] == other for other in shapes.values()) > 1}
            expected = sorted(list(p) for p in paths if not any(p[:i] in marked for i in range(1, len(p) + 1)))
            order = [list(p) for p in paths]
            random.shuffle(order)
            self.assertEqual(sorted(solve(order)), expected)

    def test_deep(self):
        paths = [["a"] * i for i in range(1, 501)]
        self.assertEqual(len(solve(paths)), 500)


if __name__ == "__main__":
    unittest.main()
