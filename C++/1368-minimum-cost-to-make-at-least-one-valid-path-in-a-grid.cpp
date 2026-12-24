// Time: O(m * n)
// Space: O(m * n)
// Topic: Graph, Zero-One BFS
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        const int rows = grid.size(), cols = grid[0].size();
        constexpr int kMoves[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
        vector<int> cost(rows * cols, INT_MAX);
        deque<int> frontier{0};
        cost[0] = 0;
        while (!frontier.empty()) {
            const int cell = frontier.front();
            frontier.pop_front();
            const int row = cell / cols, col = cell % cols;
            for (int sign = 1; sign <= 4; ++sign) {
                const int r = row + kMoves[sign - 1][0], c = col + kMoves[sign - 1][1];
                if (r < 0 || r >= rows || c < 0 || c >= cols) continue;
                // Following the existing sign is free; any other direction rewrites it once.
                const int step = grid[row][col] != sign;
                if (cost[cell] + step >= cost[r * cols + c]) continue;
                cost[r * cols + c] = cost[cell] + step;
                if (step) {
                    frontier.push_back(r * cols + c);
                } else {
                    frontier.push_front(r * cols + c);
                }
            }
        }
        return cost.back();
    }
};
