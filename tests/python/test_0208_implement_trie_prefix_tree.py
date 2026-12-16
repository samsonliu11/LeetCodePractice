import unittest

from helpers import load_solution, rng, timed

Trie = load_solution("0208-implement-trie-prefix-tree.py").Trie


def run_ops(names, args):
    trie, out = None, []
    for name, arg in zip(names, args):
        if name == "Trie":
            trie = Trie()
            out.append(None)
        else:
            out.append(getattr(trie, name)(*arg))
    return out


class TestTrie(unittest.TestCase):
    def test_example(self):
        names = ["Trie", "insert", "search", "search", "startsWith", "insert", "search"]
        args = [[], ["apple"], ["apple"], ["app"], ["app"], ["app"], ["app"]]
        self.assertEqual(run_ops(names, args), [None, None, True, False, True, None, True])

    def test_edge_cases(self):
        trie = Trie()
        self.assertFalse(trie.search("a"))
        self.assertFalse(trie.startsWith("a"))
        trie.insert("a")
        trie.insert("a")
        self.assertTrue(trie.search("a"))
        self.assertTrue(trie.startsWith("a"))
        self.assertFalse(trie.search("ab"))
        self.assertFalse(trie.startsWith("ab"))
        trie.insert("abc")
        self.assertFalse(trie.search("ab"))
        self.assertTrue(trie.startsWith("ab"))
        self.assertTrue(trie.search("a"))

    def test_random_against_set(self):
        r = rng(208)
        for _ in range(300):
            trie, words = Trie(), set()
            for _ in range(60):
                word = "".join(r.choice("abc") for _ in range(r.randint(1, 5)))
                op = r.randrange(3)
                if op == 0:
                    trie.insert(word)
                    words.add(word)
                elif op == 1:
                    self.assertEqual(trie.search(word), word in words)
                else:
                    self.assertEqual(trie.startsWith(word), any(w.startswith(word) for w in words))

    def test_max_constraints(self):
        r = rng(1)
        trie = Trie()
        long_word = "".join(r.choice("abcdefghijklmnopqrstuvwxyz") for _ in range(2000))
        words = ["".join(r.choice("abcdefghijklmnopqrstuvwxyz") for _ in range(r.randint(1, 50)))
                 for _ in range(10000)]

        def workload():
            trie.insert(long_word)
            for word in words:
                trie.insert(word)
            for word in words:
                assert trie.search(word) and trie.startsWith(word[: len(word) // 2 + 1])
            return trie.search(long_word) and not trie.search(long_word[:-1]) and trie.startsWith(long_word)

        result, seconds = timed(workload)
        self.assertTrue(result)
        self.assertLess(seconds, 5.0)


if __name__ == "__main__":
    unittest.main()
