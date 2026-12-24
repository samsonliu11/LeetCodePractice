# Time: O(n * 4^n)
# Space: O(n) auxiliary beyond the returned expressions
# Topic: Backtracking, String, Math
class Solution:
    def addOperators(self, num: str, target: int) -> list[str]:
        n = len(num)
        expressions = []

        def extend(start: int, text: str, total: int, product: int) -> None:
            # total already includes product, the trailing multiplicative term.
            if start == n:
                if total == target:
                    expressions.append(text)
                return
            for end in range(start + 1, n + 1 if num[start] != "0" else start + 2):
                operand = num[start:end]
                value = int(operand)
                if start == 0:
                    extend(end, operand, value, value)
                    continue
                extend(end, text + "+" + operand, total + value, value)
                extend(end, text + "-" + operand, total - value, -value)
                # Multiplication binds tighter, so it replaces the trailing term.
                extend(end, text + "*" + operand, total - product + product * value, product * value)

        extend(0, "", 0, 0)
        return expressions
