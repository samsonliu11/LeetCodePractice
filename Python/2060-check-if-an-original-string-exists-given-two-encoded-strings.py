# Time: O(n * m * d) for d = 1998 possible length differences
# Space: O(n * m * d)
# Topic: Dynamic Programming, Memoization, String
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        n, m = len(s1), len(s2)

        def numbers(s, i):
            # Every number that can start at i, with the position after it.
            value = 0
            while i < len(s) and s[i].isdigit():
                value = 10 * value + int(s[i])
                i += 1
                yield value, i

        # gap: length covered by s1 minus length covered by s2; the surplus is all wildcards.
        seen, stack = {(0, 0, 0)}, [(0, 0, 0)]
        while stack:
            i, j, gap = stack.pop()
            if i == n and j == m and gap == 0:
                return True
            following = []
            if gap <= 0 and i < n:
                if s1[i].isdigit():
                    following += [(after, j, gap + value) for value, after in numbers(s1, i)]
                elif gap < 0:
                    following.append((i + 1, j, gap + 1))
            if gap >= 0 and j < m:
                if s2[j].isdigit():
                    following += [(i, after, gap - value) for value, after in numbers(s2, j)]
                elif gap > 0:
                    following.append((i, j + 1, gap - 1))
            if gap == 0 and i < n and j < m and s1[i] == s2[j] and s1[i].isalpha():
                following.append((i + 1, j + 1, 0))
            for state in following:
                if state not in seen:
                    seen.add(state)
                    stack.append(state)
        return False
