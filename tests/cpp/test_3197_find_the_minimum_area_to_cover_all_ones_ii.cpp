#include "test_util.h"

#include "../../C++/3197-find-the-minimum-area-to-cover-all-ones-ii.cpp"

static int solve(vector<vector<int>> grid) {
    return Solution().minimumSum(grid);
}

int main() {
    CHECK_EQ(solve({{1, 0, 1}, {1, 1, 1}}), 5);
    CHECK_EQ(solve({{1, 0, 1, 0}, {0, 1, 0, 1}}), 5);
    for (int round = 0; round < 400; ++round) {
        const int m = test::rand_int(1, 6), n = test::rand_int(m < 3 ? 3 : 1, 6);
        vector<vector<int>> grid(m, vector<int>(n));
        set<pair<int, int>> chosen;
        for (int i = test::rand_int(3, 8); i > 0 || chosen.size() < 3; --i) {
            chosen.insert({test::rand_int(0, m - 1), test::rand_int(0, n - 1)});
        }
        for (const auto& [r, c] : chosen) grid[r][c] = 1;
        const vector<pair<int, int>> ones(chosen.begin(), chosen.end());
        int codes = 1, expected = INT_MAX;
        for (size_t i = 0; i < ones.size(); ++i) codes *= 3;
        for (int code = 0; code < codes; ++code) {
            array<array<int, 4>, 3> b;
            b.fill({99, -1, 99, -1});
            int rest = code;
            for (const auto& [r, c] : ones) {
                auto& x = b[rest % 3];
                rest /= 3;
                x = {min(x[0], r), max(x[1], r), min(x[2], c), max(x[3], c)};
            }
            int area = 0;
            bool good = true;
            for (int i = 0; i < 3; ++i) {
                good = good && b[i][1] >= 0;
                area += (b[i][1] - b[i][0] + 1) * (b[i][3] - b[i][2] + 1);
                for (int j = 0; j < i; ++j) {
                    good = good && (b[i][1] < b[j][0] || b[j][1] < b[i][0] || b[i][3] < b[j][2] || b[j][3] < b[i][2]);
                }
            }
            if (good) expected = min(expected, area);
        }
        CHECK_EQ(solve(grid), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<vector<int>>(30, vector<int>(30, 1))), 900); }), 250);
    return test::finish("3197");
}
