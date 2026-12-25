#include "test_util.h"

#include "../../C++/1210-minimum-moves-to-reach-target-with-rotations.cpp"

// Bellman-Ford style relaxation over explicit snake positions.
static int brute(const vector<vector<int>>& grid) {
    using Snake = array<int, 4>;
    const int n = grid.size();
    const auto legal = [&](const Snake& s) {
        return max(s[2], s[0]) < n && max(s[3], s[1]) < n && !grid[s[0]][s[1]] && !grid[s[2]][s[3]];
    };
    map<Snake, int> dist{{{0, 0, 0, 1}, 0}};
    for (bool changed = true; changed;) {
        changed = false;
        for (const auto& [s, d] : map<Snake, int>(dist)) {
            vector<Snake> moves{{s[0], s[1] + 1, s[2], s[3] + 1}, {s[0] + 1, s[1], s[2] + 1, s[3]}};
            if (s[0] + 1 < n && s[1] + 1 < n && !grid[s[0] + 1][s[1] + 1]) {
                if (s[0] == s[2]) moves.push_back({s[0], s[1], s[0] + 1, s[1]});
                else moves.push_back({s[0], s[1], s[0], s[1] + 1});
            }
            for (const Snake& to : moves) {
                if (legal(to) && (!dist.count(to) || dist[to] > d + 1)) {
                    dist[to] = d + 1;
                    changed = true;
                }
            }
        }
    }
    const auto goal = dist.find({n - 1, n - 2, n - 1, n - 1});
    return goal == dist.end() ? -1 : goal->second;
}

int main() {
    const auto solve = [](vector<vector<int>> grid) { return Solution().minimumMoves(grid); };
    CHECK_EQ(solve({{0, 0, 0, 0, 0, 1}, {1, 1, 0, 0, 1, 0}, {0, 0, 0, 0, 1, 1}, {0, 0, 1, 0, 1, 0}, {0, 1, 1, 0, 0, 0}, {0, 1, 1, 0, 0, 0}}),
             11);
    CHECK_EQ(solve({{0, 0, 1, 1, 1, 1}, {0, 0, 0, 0, 1, 1}, {1, 1, 0, 0, 0, 1}, {1, 1, 1, 0, 0, 1}, {1, 1, 1, 0, 0, 1}, {1, 1, 1, 0, 0, 0}}),
             9);
    CHECK_EQ(solve({{0, 0}, {0, 0}}), 1);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 6);
        auto grid = test::rand_grid(n, n, 0, 9);
        const int density = test::rand_int(1, 4);
        for (auto& row : grid) {
            for (int& cell : row) cell = cell < density;
        }
        grid[0][0] = grid[0][1] = 0;
        CHECK_EQ(solve(grid), brute(grid));
    }
    const vector<vector<int>> empty(100, vector<int>(100));
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(empty), 197); }), 100);
    return test::finish("1210");
}
