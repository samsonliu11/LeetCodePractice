# Time: O(a * n) for alphabet size a
# Space: O(a)
# Topic: Dynamic Programming, String
class Solution:
    def minimumDistance(self, word: str) -> int:
        spots = [divmod(ord(letter) - 65, 6) for letter in word]
        keys = [divmod(key, 6) for key in range(26)]

        def distance(a: tuple[int, int], b: tuple[int, int]) -> int:
            return abs(a[0] - b[0]) + abs(a[1] - b[1])

        # One finger rests on the last typed letter; cost[key] assumes the other rests on key.
        cost = [0] * 26
        for last, now in zip(spots, spots[1:]):
            # If the other finger types this letter, the first one stays behind on the last letter.
            switched = min(cost[i] + distance(key, now) for i, key in enumerate(keys))
            step = distance(last, now)
            cost = [value + step for value in cost]
            left = last[0] * 6 + last[1]
            cost[left] = min(cost[left], switched)
        return min(cost)
