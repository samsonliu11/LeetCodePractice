# Time: O(log target)
# Space: O(1)
# Topic: Dynamic Programming, Math, Greedy
class Solution:
    def leastOpsExpressTarget(self, x: int, target: int) -> int:
        # exact, over: least cost to settle the digits so far, or one unit of the next power too much.
        exact, over, price = 0, float("inf"), 2
        power = 0
        while target:
            target, digit = divmod(target, x)
            exact, over = (min(exact + digit * price, over + (digit + 1) * price),
                           min(exact + (x - digit) * price, over + (x - digit - 1) * price))
            power += 1
            price = power
        # The leading term needs no sign.
        return min(exact, over + price) - 1
