# Time: O(n) for n source characters
# Space: O(n)
# Topic: String, State Machine
class Solution:
    def removeComments(self, source: list[str]) -> list[str]:
        result = []
        kept = []
        in_block = False
        for line in source:
            i = 0
            while i < len(line):
                pair = line[i:i + 2]
                if in_block:
                    if pair == "*/":
                        in_block = False
                        i += 1
                elif pair == "/*":
                    in_block = True
                    i += 1
                elif pair == "//":
                    break
                else:
                    kept.append(line[i])
                i += 1
            # An open block comment joins this line with the one where it closes.
            if not in_block and kept:
                result.append("".join(kept))
                kept = []
        return result
