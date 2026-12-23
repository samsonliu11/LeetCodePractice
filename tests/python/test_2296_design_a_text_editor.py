import unittest

from helpers import load_solution, rng, timed

module = load_solution("2296-design-a-text-editor.py")


class DesignATextEditorTest(unittest.TestCase):
    def test_example(self):
        editor = module.TextEditor()
        editor.addText("leetcode")
        self.assertEqual(editor.deleteText(4), 4)
        editor.addText("practice")
        self.assertEqual(editor.cursorRight(3), "etpractice")
        self.assertEqual(editor.cursorLeft(8), "leet")
        self.assertEqual(editor.deleteText(10), 4)
        self.assertEqual(editor.cursorLeft(2), "")
        self.assertEqual(editor.cursorRight(6), "practi")

    def test_random_traces(self):
        random = rng()
        for _ in range(300):
            editor, text, cursor = module.TextEditor(), "", 0
            for _ in range(80):
                action, k = random.randrange(4), random.randint(1, 15)
                if action == 0:
                    added = "".join(random.choices("abcxyz", k=k))
                    editor.addText(added)
                    text = text[:cursor] + added + text[cursor:]
                    cursor += k
                elif action == 1:
                    deleted = min(k, cursor)
                    self.assertEqual(editor.deleteText(k), deleted)
                    text = text[:cursor - deleted] + text[cursor:]
                    cursor -= deleted
                else:
                    cursor = max(0, cursor - k) if action == 2 else min(len(text), cursor + k)
                    move = editor.cursorLeft if action == 2 else editor.cursorRight
                    self.assertEqual(move(k), text[max(0, cursor - 10):cursor])

    def test_large(self):
        def run():
            editor = module.TextEditor()
            for _ in range(10000):
                editor.addText("a" * 40)
            for _ in range(5000):
                editor.cursorLeft(40)
            for _ in range(5000):
                editor.cursorRight(40)
            return editor.deleteText(40)
        deleted, seconds = timed(run)
        self.assertEqual(deleted, 40)
        self.assertLess(seconds, 2)


if __name__ == "__main__":
    unittest.main()
