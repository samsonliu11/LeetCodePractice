# Time: O(n + w * m) expected for w generated words of length up to m
# Space: O(w * m)
# Topic: String, Parsing, Recursion
class Solution:
    def braceExpansionII(self, expression: str) -> list[str]:
        at = 0

        def union() -> set[str]:
            """Comma-separated alternatives."""
            nonlocal at
            words = sequence()
            while at < len(expression) and expression[at] == ",":
                at += 1
                words |= sequence()
            return words

        def sequence() -> set[str]:
            """Adjacent letters and brace groups, concatenated."""
            nonlocal at
            words = {""}
            while at < len(expression) and expression[at] not in ",}":
                if expression[at] == "{":
                    at += 1
                    part = union()
                else:
                    part = {expression[at]}
                # Skips the letter or the closing brace.
                at += 1
                words = {head + tail for head in words for tail in part}
            return words

        return sorted(union())
