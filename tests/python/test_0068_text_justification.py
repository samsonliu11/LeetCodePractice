import unittest

from helpers import load_solution, rng, timed

module = load_solution("0068-text-justification.py")
solve = module.Solution().fullJustify


def reference(words, width):
    """Pads gaps one space at a time in round-robin order."""
    lines, i = [], 0
    while i < len(words):
        j = i + 1
        while j < len(words) and len(" ".join(words[i:j + 1])) <= width:
            j += 1
        gaps = [1] * (j - i - 1) + [0]
        if j == len(words) or j - i == 1:
            gaps[-1] = width - len(" ".join(words[i:j]))
        else:
            turn = 0
            while sum(map(len, words[i:j])) + sum(gaps) < width:
                gaps[turn] += 1
                turn = (turn + 1) % (j - i - 1)
        lines.append("".join(word + " " * gap for word, gap in zip(words[i:j], gaps)))
        i = j
    return lines


class TextJustificationTest(unittest.TestCase):
    def test_examples(self):
        self.assertEqual(solve(["This", "is", "an", "example", "of", "text", "justification."], 16),
                         ["This    is    an", "example  of text", "justification.  "])
        self.assertEqual(solve(["What", "must", "be", "acknowledgment", "shall", "be"], 16),
                         ["What   must   be", "acknowledgment  ", "shall be        "])
        self.assertEqual(solve(["Science", "is", "what", "we", "understand", "well", "enough", "to", "explain", "to",
                                "a", "computer.", "Art", "is", "everything", "else", "we", "do"], 20),
                         ["Science  is  what we", "understand      well", "enough to explain to",
                          "a  computer.  Art is", "everything  else  we", "do                  "])
        self.assertEqual(solve(["a"], 1), ["a"])

    def test_random(self):
        random = rng()
        for _ in range(3000):
            width = random.randint(1, 25)
            words = ["x" * random.randint(1, min(width, 9)) for _ in range(random.randint(1, 15))]
            result = solve(words, width)
            self.assertEqual(result, reference(words, width), (words, width))
            self.assertTrue(all(len(line) == width for line in result))

    def test_large(self):
        result, seconds = timed(solve, ["a"] * 300, 100)
        self.assertEqual(len(result), 6)
        self.assertLess(seconds, 0.1)


if __name__ == "__main__":
    unittest.main()
