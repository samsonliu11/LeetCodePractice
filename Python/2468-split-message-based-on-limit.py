# Time: O(n) for message length n
# Space: O(n)
# Topic: String, Simulation, Math
class Solution:
    def splitMessage(self, message: str, limit: int) -> list[str]:
        n, digits = len(message), 0
        for parts in range(1, n + 1):
            width = len(str(parts))
            digits += width
            # Characters left for text once all suffixes <a/b> are written.
            if limit <= 2 * width + 3:
                return []
            if parts * (limit - 3 - width) - digits < n:
                continue
            pieces, at = [], 0
            for a in range(1, parts + 1):
                suffix = f"<{a}/{parts}>"
                pieces.append(message[at:at + limit - len(suffix)] + suffix)
                at += limit - len(suffix)
            return pieces
        return []
