# Time: O(n * 2^p) for p parentheses
# Space: O(n) auxiliary beyond the returned strings
# Topic: Backtracking, String
class Solution:
    def removeInvalidParentheses(self, s: str) -> list[str]:
        # Exactly the unmatched parentheses of each kind have to go.
        extra_open = extra_close = 0
        for letter in s:
            if letter == "(":
                extra_open += 1
            elif letter == ")":
                if extra_open:
                    extra_open -= 1
                else:
                    extra_close += 1
        repaired = []

        def build(start: int, kept: str, depth: int, opens: int, closes: int) -> None:
            if start == len(s):
                if depth == opens == closes == 0:
                    repaired.append(kept)
                return
            letter = s[start]
            if letter not in "()":
                build(start + 1, kept + letter, depth, opens, closes)
                return
            end = start
            while end < len(s) and s[end] == letter:
                end += 1
            # Only the number removed from a run matters, which rules out duplicates.
            for removed in range(end - start + 1):
                left = end - start - removed
                if letter == "(" and removed <= opens:
                    build(end, kept + letter * left, depth + left, opens - removed, closes)
                elif letter == ")" and removed <= closes and left <= depth:
                    build(end, kept + letter * left, depth - left, opens, closes - removed)

        build(0, "", 0, extra_open, extra_close)
        return repaired
