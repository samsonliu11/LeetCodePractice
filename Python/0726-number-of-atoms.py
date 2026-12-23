# Time: O(n + a log a) for a distinct atoms
# Space: O(n)
# Topic: Stack, Parsing
from collections import Counter


class Solution:
    def countOfAtoms(self, formula: str) -> str:
        counts = Counter()
        multipliers = [1]
        # Scanning backwards meets each multiplier before the unit it applies to.
        end = len(formula)
        digits_end = end
        i = end - 1
        while i >= 0:
            char = formula[i]
            if char.isdigit():
                i -= 1
                continue
            if char.islower():
                name_end = i + 1
                while formula[i].islower():
                    i -= 1
            else:
                name_end = i + 1
            count = int(formula[name_end:digits_end] or 1)
            if char == ")":
                multipliers.append(multipliers[-1] * count)
            elif char == "(":
                multipliers.pop()
            else:
                counts[formula[i:name_end]] += multipliers[-1] * count
            digits_end = i
            i -= 1
        return "".join(
            atom + (str(count) if count > 1 else "") for atom, count in sorted(counts.items())
        )
