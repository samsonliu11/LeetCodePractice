# Time: O(2^n * n)
# Space: O(2^n)
# Topic: Sorting, Recursion, Two Pointers
class Solution:
    def recoverArray(self, n: int, sums: list[int]) -> list[int]:
        answer = []
        sums = sorted(sums)
        while len(sums) > 1:
            # The two largest sums differ by the smallest absolute value among the elements.
            size = sums[-1] - sums[-2]
            # Pair every sum without the element with the sum that is larger by its size.
            without, partners = [], []
            for value in sums:
                if len(partners) < len(without) and without[len(partners)] + size == value:
                    partners.append(value)
                else:
                    without.append(value)
            # The empty sum 0 must remain among the sums without this element.
            if 0 in without:
                answer.append(size)
                sums = without
            else:
                answer.append(-size)
                sums = partners
        return answer
