# Time: O(n * min(k, n))
# Space: O(min(k, n))
# Topic: Dynamic Programming
class Solution:
    def maxProfit(self, k: int, prices: list[int]) -> int:
        # More than n // 2 trades cannot all be profitable.
        k = min(k, len(prices) // 2)
        # Best balance after t sales (cash) and while holding the share of trade t + 1 (held).
        cash, held = [0] * (k + 1), [float("-inf")] * k
        for price in prices:
            for t in range(k):
                held[t] = max(held[t], cash[t] - price)
                cash[t + 1] = max(cash[t + 1], held[t] + price)
        return cash[k]
