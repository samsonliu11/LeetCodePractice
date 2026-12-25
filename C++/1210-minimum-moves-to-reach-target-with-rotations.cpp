// Time: O(n^2)
// Space: O(n^2)
// Topic: Matrix, Breadth-First Search
class Solution {
public:
    int minimumMoves(vector<vector<int>>& grid) {
        const int n = grid.size();
        const auto open = [&](int r, int c) { return r < n && c < n && grid[r][c] == 0; };
        // State: tail cell and orientation (0 horizontal, 1 vertical).
        vector<char> seen(2 * n * n);
        vector<array<int, 3>> frontier{{0, 0, 0}};
        seen[0] = 1;
        for (int moves = 0; !frontier.empty(); ++moves) {
            vector<array<int, 3>> next;
            const auto visit = [&](int r, int c, int vertical) {
                char& mark = seen[2 * (r * n + c) + vertical];
                if (!mark) next.push_back({r, c, vertical});
                mark = 1;
            };
            for (const auto& [r, c, vertical] : frontier) {
                if (r == n - 1 && c == n - 2 && !vertical) return moves;
                const int down = vertical ? 2 : 1, right = vertical ? 1 : 2;
                const bool diagonal = open(r + 1, c + 1);
                const bool can_right = open(r, c + right) && (!vertical || diagonal);
                const bool can_down = open(r + down, c) && (vertical || diagonal);
                if (can_right) visit(r, c + 1, vertical);
                if (can_down) visit(r + 1, c, vertical);
                // A rotation sweeps the same 2x2 block that a sideways move needs.
                if (vertical ? can_right : can_down) visit(r, c, !vertical);
            }
            frontier.swap(next);
        }
        return -1;
    }
};
