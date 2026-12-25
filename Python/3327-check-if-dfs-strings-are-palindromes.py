# Time: O(n)
# Space: O(n)
# Topic: Tree, Depth-First Search, String, Palindrome
class Solution:
    def findAnswer(self, parent: list[int], s: str) -> list[bool]:
        n = len(parent)
        children = [[] for _ in range(n)]
        for v in range(1, n):
            children[parent[v]].append(v)
        # Popping the largest child first lists the nodes in reversed postorder.
        order, stack = [], [0]
        while stack:
            v = stack.pop()
            order.append(v)
            stack += children[v]
        size = [1] * n
        for v in reversed(order):
            if v:
                size[parent[v]] += size[v]
        # radius[c]: longest palindrome of the padded text centred at c, in original characters.
        text = "|".join(["", *(s[v] for v in order), ""])
        radius, centre, right = [0] * len(text), 0, 0
        for c in range(len(text)):
            r = min(right - c, radius[2 * centre - c]) if c < right else 0
            while c - r > 0 and c + r + 1 < len(text) and text[c - r - 1] == text[c + r + 1]:
                r += 1
            radius[c] = r
            if c + r > right:
                centre, right = c, c + r
        answer = [False] * n
        for start, v in enumerate(order):
            # A palindrome reads the same in reversed postorder: positions start..start+size-1.
            answer[v] = radius[2 * start + size[v]] >= size[v]
        return answer
