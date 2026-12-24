# Time: O(S) for the S = 6! board states
# Space: O(S)
# Topic: Breadth-First Search, Hash Table
class Solution:
    def slidingPuzzle(self, board: list[list[int]]) -> int:
        neighbors = ((1, 3), (0, 2, 4), (1, 5), (0, 4), (1, 3, 5), (2, 4))
        start, goal = "".join(str(tile) for row in board for tile in row), "123450"
        # Moves are reversible, so expanding the smaller side of a two-ended search is valid.
        near, far = {start}, {goal}
        seen = near | far
        moves = 0
        while near:
            if near & far:
                return moves
            following = set()
            for state in near:
                gap = state.index("0")
                for tile in neighbors[gap]:
                    low, high = sorted((gap, tile))
                    after = state[:low] + state[high] + state[low + 1:high] + state[low] + state[high + 1:]
                    if after in far:
                        return moves + 1
                    if after not in seen:
                        seen.add(after)
                        following.add(after)
            near, far = (following, far) if len(following) <= len(far) or not following else (far, following)
            moves += 1
        return -1
