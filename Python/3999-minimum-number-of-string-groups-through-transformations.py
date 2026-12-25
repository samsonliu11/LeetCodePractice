# Time: O(c) for total word length c
# Space: O(c)
# Topic: String, Hash Table, Two Pointers
class Solution:
    def minimumGroups(self, words: list[str]) -> int:

        def least_rotation(text):
            n = len(text)
            i, j, same = 0, 1, 0
            # Two candidate starts race; the loser and its next `same` starts cannot be least.
            while j < n and same < n:
                a, b = text[(i + same) % n], text[(j + same) % n]
                if a == b:
                    same += 1
                    continue
                if a > b:
                    i, j = j, max(i + same, j) + 1
                else:
                    j += same + 1
                same = 0
            return text[i:] + text[:i]

        return len({(least_rotation(word[::2]), least_rotation(word[1::2])) for word in words})
