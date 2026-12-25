# Time: O(n * sqrt(n))
# Space: O(n)
# Topic: Linked List, Counting, Enumeration
class Solution:
    def countStaircase(self, nums: list[int]) -> int:
        n = len(nums)
        # Positions grouped by value; place[i] is where i stands in that list.
        grouped = sorted(range(n), key=nums.__getitem__)
        place, stop = [0] * n, [0] * n
        for at in range(n - 1, -1, -1):
            i = grouped[at]
            place[i] = at
            last = at + 1 == n or nums[grouped[at + 1]] != nums[i]
            stop[i] = at + 1 if last else stop[grouped[at + 1]]
        # Linked list of the first occurrences from the current start on.
        after, before = list(range(1, n + 2)), list(range(-1, n))
        head = n
        total = 0
        for start in range(n - 1, -1, -1):
            at = place[start]
            if at + 1 < stop[start]:
                # The former first occurrence of this value is no longer the first.
                old = grouped[at + 1]
                if old == head:
                    head = after[old]
                else:
                    after[before[old]] = after[old]
                    before[after[old]] = before[old]
            after[start] = head
            before[head] = start
            head = i = start
            # needed: latest c-th occurrence of a c-th value; spare: earliest one too many.
            needed, spare, end, c = start, n, start, 1
            while i < n:
                at = place[i] + c - 1
                if at >= stop[i]:
                    break
                if grouped[at] > needed:
                    needed = grouped[at]
                if at + 1 < stop[i] and grouped[at + 1] < spare:
                    spare = grouped[at + 1]
                if end >= spare or end >= n:
                    break
                # All counts reached within 1 + ... + c elements leaves no room for anything else.
                total += needed <= end
                c += 1
                end += c
                i = after[i]
        return total
