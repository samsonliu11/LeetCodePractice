# Time: O(n)
# Space: O(1) besides the result
# Topic: String, Two Pointers
class Solution:
    def lastSubstring(self, s: str) -> str:
        # The answer is a suffix. s[best:] and s[rival:] agree on the first `same` letters.
        best, rival, same = 0, 1, 0
        while rival + same < len(s):
            a, b = s[best + same], s[rival + same]
            if a == b:
                same += 1
                continue
            if a > b:
                # Starts inside the rival's matched part lose to the same offsets after best.
                rival += same + 1
            else:
                best = max(best + same + 1, rival)
                rival = best + 1
            same = 0
        return s[best:]
