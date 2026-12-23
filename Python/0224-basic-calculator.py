# Time: O(n)
# Space: O(n)
# Topic: Stack, Expression Parsing
class Solution:
    def calculate(self, s: str) -> int:
        total = number = 0
        sign = 1
        # signs[-1] is the sign applied to the whole enclosing parenthesis.
        signs = [1]
        for char in s:
            if char.isdigit():
                number = number * 10 + int(char)
            elif char in "+-":
                total += sign * number
                number = 0
                sign = signs[-1] if char == "+" else -signs[-1]
            elif char == "(":
                signs.append(sign)
            elif char == ")":
                signs.pop()
        return total + sign * number
