# Time: O(n * d * log n) for d = 10 digits
# Space: O(n)
# Topic: Greedy, Fenwick Tree, Queue
class Solution:
    def minInteger(self, num: str, k: int) -> str:
        n = len(num)
        # Positions of each digit, with the leftmost unused one on top.
        places = {digit: [] for digit in '0123456789'}
        for i in range(n - 1, -1, -1):
            places[num[i]].append(i)

        # Fenwick tree over the digits already moved to the front.
        moved = [0] * (n + 1)
        used = [False] * n
        result = []
        while k > 0 and len(result) < n:
            for digit, stack in places.items():
                if not stack:
                    continue
                # The cost is the number of remaining digits in front of this one.
                cost = i = stack[-1]
                if i - len(result) > k:
                    continue
                while i:
                    cost -= moved[i]
                    i &= i - 1
                if cost <= k:
                    k -= cost
                    result.append(digit)
                    at = stack.pop()
                    used[at] = True
                    at += 1
                    while at <= n:
                        moved[at] += 1
                        at += at & -at
                    break
        result += [digit for digit, gone in zip(num, used) if not gone]
        return ''.join(result)
