import unittest

from helpers import load_solution, rng

module = load_solution("3816-lexicographically-smallest-string-after-deleting-duplicate-characters.py")
solve = module.Solution().lexSmallestAfterDeletion


class LexicographicallySmallestStringAfterDeletingDuplicateCharactersTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('aaccb'), 'aacb')
        self.assertEqual(solve('z'), 'z')

    def test_random(self):
        random = rng()
        for _ in range(800):
            s = "".join(random.choices("abcd", k=random.randint(1, 9)))
            seen, stack = {s}, [s]
            while stack:
                t = stack.pop()
                for i, c in enumerate(t):
                    if t.count(c) > 1 and t[:i] + t[i + 1:] not in seen:
                        seen.add(t[:i] + t[i + 1:])
                        stack.append(t[:i] + t[i + 1:])
            self.assertEqual(solve(s), min(seen))


if __name__ == "__main__":
    unittest.main()
