# Time: O(d * n) for d = 10 digits
# Space: O(n)
# Topic: Greedy, String
class Solution:
    def isTransformable(self, s: str, t: str) -> bool:
        # Positions of each digit in s, first occurrence on top.
        places = [[] for _ in range(10)]
        for i in range(len(s) - 1, -1, -1):
            places[int(s[i])].append(i)
        for letter in t:
            digit = int(letter)
            if not places[digit]:
                return False
            # Sorting pairs only ever moves a digit left past larger ones, never past smaller ones.
            first = places[digit].pop()
            if any(smaller and smaller[-1] < first for smaller in places[:digit]):
                return False
        return True
