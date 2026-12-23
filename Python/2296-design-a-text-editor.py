# Time: O(L) per addText, O(k) per other operation
# Space: O(n)
# Topic: Stack, String
class TextEditor:
    PREVIEW = 10

    def __init__(self):
        self.left = []
        # Text after the cursor, reversed so its nearest character is on top.
        self.right = []

    def addText(self, text: str) -> None:
        self.left.extend(text)

    def deleteText(self, k: int) -> int:
        deleted = min(k, len(self.left))
        del self.left[len(self.left) - deleted:]
        return deleted

    def cursorLeft(self, k: int) -> str:
        for _ in range(min(k, len(self.left))):
            self.right.append(self.left.pop())
        return self._preview()

    def cursorRight(self, k: int) -> str:
        for _ in range(min(k, len(self.right))):
            self.left.append(self.right.pop())
        return self._preview()

    def _preview(self) -> str:
        return "".join(self.left[-self.PREVIEW:])
