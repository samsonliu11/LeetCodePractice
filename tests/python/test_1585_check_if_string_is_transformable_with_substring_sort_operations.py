import unittest

from helpers import load_solution, rng, timed

module = load_solution("1585-check-if-string-is-transformable-with-substring-sort-operations.py")
solve = module.Solution().isTransformable


def brute(s):
    seen, stack = {s}, [s]
    while stack:
        now = stack.pop()
        for i in range(len(now)):
            for j in range(i + 2, len(now) + 1):
                to = now[:i] + "".join(sorted(now[i:j])) + now[j:]
                if to not in seen:
                    seen.add(to)
                    stack.append(to)
    return seen


class CheckIfStringIsTransformableWithSubstringSortOperationsTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('84532', '34852'), True)
        self.assertEqual(solve('34521', '23415'), True)
        self.assertEqual(solve('12345', '12435'), False)

    def test_random(self):
        random = rng()
        for _ in range(300):
            s = "".join(random.choices("0123", k=random.randint(1, 6)))
            reachable = brute(s)
            for _ in range(15):
                t = "".join(random.sample(s, len(s)))
                self.assertEqual(solve(s, t), t in reachable, (s, t))
            self.assertTrue(all(solve(s, t) for t in reachable))
        self.assertFalse(solve("1", "2"))

    def test_large(self):
        s = "9876543210" * 10**4
        result, seconds = timed(solve, s, "".join(sorted(s)))
        self.assertTrue(result)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
