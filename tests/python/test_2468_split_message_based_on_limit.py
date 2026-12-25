import unittest

from helpers import load_solution, rng

module = load_solution("2468-split-message-based-on-limit.py")
solve = module.Solution().splitMessage


class SplitMessageBasedOnLimitTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve('this is really a very awesome message', 9), ['thi<1/14>', 's i<2/14>', 's r<3/14>', 'eal<4/14>', 'ly <5/14>', 'a v<6/14>', 'ery<7/14>', ' aw<8/14>', 'eso<9/14>', 'me<10/14>', ' m<11/14>', 'es<12/14>', 'sa<13/14>', 'ge<14/14>'])
        self.assertEqual(solve('short message', 15), ['short mess<1/2>', 'age<2/2>'])

    def test_random(self):
        random = rng()
        solved = 0
        for _ in range(1500):
            message = "".join(random.choices("ab ", k=random.randint(1, 60)))
            limit = random.randint(1, 14)
            expected = []
            for parts in range(1, len(message) + 1):
                pieces, rest = [], message
                for a in range(1, parts + 1):
                    suffix = f"<{a}/{parts}>"
                    room = limit - len(suffix)
                    if room < 0:
                        break
                    pieces.append(rest[:room] + suffix)
                    rest = rest[room:]
                if len(pieces) == parts and not rest and all(len(p) == limit for p in pieces[:-1]):
                    expected = pieces
                    break
            solved += bool(expected)
            self.assertEqual(solve(message, limit), expected)
        self.assertGreater(solved, 400)


if __name__ == "__main__":
    unittest.main()
