# Time: O(n + m)
# Space: O(n + m)
# Topic: String Matching, Two Pointers, String
class Solution:
    def shortestMatchingSubstring(self, s: str, p: str) -> int:
        n = len(s)

        def occurrences(part):
            if not part:
                return list(range(n + 1))
            m = len(part)
            border, j = [0] * (m + 1), 0
            for i in range(1, m):
                while j and part[i] != part[j]:
                    j = border[j]
                j += part[i] == part[j]
                border[i + 1] = j
            found, j = [], 0
            for i, c in enumerate(s):
                while j and (j == m or c != part[j]):
                    j = border[j]
                j += c == part[j]
                if j == m:
                    found.append(i - m + 1)
            return found

        first, middle, last = p.split("*")
        starts, ends = occurrences(first), occurrences(last)
        best, i, k = n + 1, 0, 0
        for at in occurrences(middle):
            # Latest first piece that ends by here, earliest last piece that starts after.
            while i < len(starts) and starts[i] + len(first) <= at:
                i += 1
            while k < len(ends) and ends[k] < at + len(middle):
                k += 1
            if k == len(ends):
                break
            if i:
                best = min(best, ends[k] + len(last) - starts[i - 1])
        return best if best <= n else -1
