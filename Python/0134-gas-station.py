# Time: O(n)
# Space: O(1)
# Topic: Greedy

class Solution:
    def canCompleteCircuit(self, gas: list[int], cost: list[int]) -> int:
        total = tank = start = 0
        for i, (g, c) in enumerate(zip(gas, cost)):
            total += g - c
            tank += g - c
            # Running dry at i rules out every start in [start, i], since each began with tank >= 0.
            if tank < 0:
                start = i + 1
                tank = 0
        return start if total >= 0 else -1
