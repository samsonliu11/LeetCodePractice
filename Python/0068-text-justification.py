# Time: O(T) for T output characters
# Space: O(maxWidth) auxiliary beyond the returned lines
# Topic: Greedy, String
class Solution:
    def fullJustify(self, words: list[str], maxWidth: int) -> list[str]:
        lines = []
        line, letters = [], 0
        for word in words:
            # len(line) counts the single spaces needed once the word is added.
            if letters + len(line) + len(word) > maxWidth:
                lines.append(self._justify(line, maxWidth - letters))
                line, letters = [], 0
            line.append(word)
            letters += len(word)
        lines.append(" ".join(line).ljust(maxWidth))
        return lines

    def _justify(self, line: list[str], spaces: int) -> str:
        if len(line) == 1:
            return line[0] + " " * spaces
        width, wider = divmod(spaces, len(line) - 1)
        gap = " " * width
        # The leftmost gaps absorb the remainder.
        return (gap + " ").join(line[:wider] + [""]) + gap.join(line[wider:])
