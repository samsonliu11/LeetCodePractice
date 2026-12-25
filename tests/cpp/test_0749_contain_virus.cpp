#include "test_util.h"

#include "../../C++/0749-contain-virus.cpp"

static int solve(vector<vector<int>> isInfected) {
    return Solution().containVirus(isInfected);
}

using Cell = pair<int, int>;

static set<Cell> around(const Cell& cell, int m, int n) {
    set<Cell> result;
    for (const auto& [dr, dc] : vector<Cell>{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}) {
        const int r = cell.first + dr, c = cell.second + dc;
        if (r >= 0 && c >= 0 && r < m && c < n) result.insert({r, c});
    }
    return result;
}

// Returns -1 when some day has a tie.
static int brute(const vector<vector<int>>& grid) {
    const int m = static_cast<int>(grid.size()), n = static_cast<int>(grid[0].size());
    set<Cell> active, fenced;
    for (int r = 0; r < m; ++r) {
        for (int c = 0; c < n; ++c) {
            if (grid[r][c]) active.insert({r, c});
        }
    }
    int walls = 0;
    while (true) {
        vector<pair<set<Cell>, set<Cell>>> regions;
        auto left = active;
        while (!left.empty()) {
            set<Cell> region{*left.begin()}, danger;
            for (bool grown = true; grown;) {
                grown = false;
                for (const Cell& cell : set<Cell>(region)) {
                    for (const Cell& next : around(cell, m, n)) {
                        if (left.count(next)) grown |= region.insert(next).second;
                        else if (!fenced.count(next) && !active.count(next)) danger.insert(next);
                    }
                }
            }
            for (const Cell& cell : region) left.erase(cell);
            regions.push_back({region, danger});
        }
        size_t most = 0, times = 0;
        for (const auto& region : regions) most = max(most, region.second.size());
        for (const auto& region : regions) times += region.second.size() == most;
        if (most == 0) return walls;
        if (times > 1) return -1;
        for (const auto& [region, danger] : regions) {
            if (danger.size() < most) {
                active.insert(danger.begin(), danger.end());
                continue;
            }
            for (const Cell& cell : region) {
                for (const Cell& next : around(cell, m, n)) walls += static_cast<int>(danger.count(next));
                active.erase(cell);
                fenced.insert(cell);
            }
        }
    }
}

int main() {
    CHECK_EQ(solve({{0, 1, 0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 0}}), 10);
    CHECK_EQ(solve({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}), 4);
    CHECK_EQ(solve({{1, 1, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 1, 0, 1, 1, 1, 1, 1}, {1, 1, 1, 0, 0, 0, 0, 0, 0}}), 13);
    int checked = 0;
    for (int round = 0; round < 1500; ++round) {
        auto grid = test::rand_grid(test::rand_int(1, 7), test::rand_int(1, 7), 0, 3);
        for (auto& row : grid) {
            for (int& x : row) x = x == 0;
        }
        const int expected = brute(grid);
        if (expected < 0) continue;
        ++checked;
        CHECK_EQ(solve(grid), expected);
    }
    CHECK(checked > 200);
    return test::finish("749");
}
