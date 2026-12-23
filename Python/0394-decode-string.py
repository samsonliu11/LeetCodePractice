# Time: O(n + d * L) for nesting depth d and output length L
# Space: O(n + L)
# Topic: Stack, String
class Solution:
    def decodeString(self, s: str) -> str:
        stack = []
        parts = []
        count = 0
        for char in s:
            if char.isdigit():
                count = count * 10 + int(char)
            elif char == "[":
                stack.append((parts, count))
                parts = []
                count = 0
            elif char == "]":
                segment = "".join(parts)
                parts, repeat = stack.pop()
                parts.append(segment * repeat)
            else:
                parts.append(char)
        return "".join(parts)
