# Time: O(m^3 * v^2) worst case for m operands and v = 1001 values, far less in practice
# Space: O(m^2 * v)
# Topic: Dynamic Programming, Intervals, Bit Manipulation
class Solution:
    def scoreOfStudents(self, s: str, answers: list[int]) -> int:
        limit = 1000
        numbers, signs = [int(c) for c in s[::2]], s[1::2]
        m = len(numbers)
        # values[i][j]: results up to the limit; limit + 1 stands for anything larger.
        values = [[set() for _ in range(m)] for _ in range(m)]
        for i in range(m - 1, -1, -1):
            values[i][i] = {numbers[i]}
            for j in range(i + 1, m):
                found = values[i][j]
                for k in range(i, j):
                    left, right = values[i][k], values[k + 1][j]
                    if signs[k] == "+":
                        found.update(min(a + b, limit + 1) for a in left for b in right)
                    else:
                        found.update(min(a * b, limit + 1) for a in left for b in right)
        # Digits, + and * alone: products of sums are impossible, so split by hand.
        correct = 0
        for term in s.split("+"):
            product = 1
            for factor in term.split("*"):
                product *= int(factor)
            correct += product
        reachable = values[0][-1]
        return sum(5 if x == correct else 2 * (x in reachable) for x in answers)
