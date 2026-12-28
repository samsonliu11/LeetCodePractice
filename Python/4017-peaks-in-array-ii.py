# Time: O(n + q log n)
# Space: O(n)
# Topic: Array, Segment Tree, Combinatorics


def merge(left, right):
    if left is None:
        return right
    if right is None:
        return left
    gap = right[0] - left[1]
    return left[0], right[1], left[2] + right[2] + gap * gap


class Solution:
    def countOfPeaks(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        n, values = len(nums), nums[:]
        size = 1 << (n - 1).bit_length()
        # A node is None without peaks, otherwise its first peak, its last peak, and the sum of
        # squared gaps between its consecutive peaks.
        tree = [None] * (2 * size)
        for i in range(1, n - 1):
            if values[i - 1] < values[i] > values[i + 1]:
                tree[size + i] = (i, i, 0)
        for node in range(size - 1, 0, -1):
            tree[node] = merge(tree[2 * node], tree[2 * node + 1])

        def update(index, value):
            values[index] = value
            low = high = 0
            for i in range(max(index - 1, 1), min(index + 1, n - 2) + 1):
                peak = values[i - 1] < values[i] > values[i + 1]
                if peak != (tree[size + i] is not None):
                    tree[size + i] = (i, i, 0) if peak else None
                    high = size + i
                    low = low or high
            # Changed leaves are at most two apart, so each level has at most two nodes to redo.
            while low != high:
                low >>= 1
                high >>= 1
                tree[low] = merge(tree[2 * low], tree[2 * low + 1])
                if low != high:
                    tree[high] = merge(tree[2 * high], tree[2 * high + 1])
            # On the single path left, carry the node upward and read only its sibling.
            node, now = low, tree[low]
            while node > 1:
                other = tree[node ^ 1]
                if now is None:
                    now = other
                elif other is not None:
                    first, last, squares = now
                    start, end, more = other
                    if node & 1:
                        gap = first - end
                        now = (start, last, squares + more + gap * gap)
                    else:
                        gap = start - last
                        now = (first, end, squares + more + gap * gap)
                node >>= 1
                tree[node] = now

        def count(left, right):
            # The peaks strictly inside (left, right) cut it into gaps. A subarray has no inner
            # peak exactly when it fits in one gap, so length^2 - sum(gap^2) is twice the count.
            before, after, total = left, right, 0
            low, high = size + left + 1, size + right
            while low < high:
                if low & 1:
                    node = tree[low]
                    if node is not None:
                        first, last, squares = node
                        gap = first - before
                        total += squares + gap * gap
                        before = last
                    low += 1
                if high & 1:
                    high -= 1
                    node = tree[high]
                    if node is not None:
                        first, last, squares = node
                        gap = after - last
                        total += squares + gap * gap
                        after = first
                low >>= 1
                high >>= 1
            gap, length = after - before, right - left
            return (length * length - total - gap * gap) // 2

        answer = []
        for kind, a, b in queries:
            if kind == 2:
                update(a, b)
            else:
                answer.append(count(a, b))
        return answer
