import unittest

from helpers import load_solution, rng, timed

Solution = load_solution("0336-palindrome-pairs.py").Solution


def brute(words):
    out = []
    for i, a in enumerate(words):
        for j, b in enumerate(words):
            if i != j and a + b == (a + b)[::-1]:
                out.append([i, j])
    return sorted(out)


class TestPalindromePairs(unittest.TestCase):
    def run_case(self, words):
        got = Solution().palindromePairs(words)
        self.assertEqual(len(got), len(set(map(tuple, got))))
        return sorted(got)

    def test_examples(self):
        self.assertEqual(
            self.run_case(["abcd", "dcba", "lls", "s", "sssll"]), sorted([[0, 1], [1, 0], [3, 2], [2, 4]])
        )
        self.assertEqual(self.run_case(["bat", "tab", "cat"]), [[0, 1], [1, 0]])
        self.assertEqual(self.run_case(["a", ""]), [[0, 1], [1, 0]])

    def test_edge_cases(self):
        self.assertEqual(self.run_case([""]), [])
        self.assertEqual(self.run_case(["abc"]), [])
        self.assertEqual(self.run_case(["", "aba", "ab"]), [[0, 1], [1, 0], [2, 1]])
        self.assertEqual(self.run_case(["a", "aa", "aaa"]), brute(["a", "aa", "aaa"]))

    def test_random_against_brute(self):
        r = rng(336)
        for _ in range(1500):
            pool = set()
            for _ in range(r.randint(1, 12)):
                pool.add("".join(r.choice("ab") for _ in range(r.randint(0, 5))))
            words = list(pool)
            r.shuffle(words)
            self.assertEqual(self.run_case(words), brute(words))

    def test_max_constraints(self):
        r = rng(1)
        words = list({"".join(r.choice("ab") for _ in range(300)) for _ in range(5000)})
        words.append("a" * 299)

        def workload():
            return Solution().palindromePairs(words)

        _, seconds = timed(workload)
        self.assertLess(seconds, 20.0)


if __name__ == "__main__":
    unittest.main()
