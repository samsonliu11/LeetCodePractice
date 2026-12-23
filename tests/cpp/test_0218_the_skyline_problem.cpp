#include "test_util.h"

#include "../../C++/0218-the-skyline-problem.cpp"

static vector<vector<int>> brute(const vector<vector<int>>& buildings, int limit) {
    vector<vector<int>> skyline;
    int previous = 0;
    for (int x = 0; x <= limit; ++x) {
        int height = 0;
        for (const auto& b : buildings) {
            if (b[0] <= x && x < b[1]) height = max(height, b[2]);
        }
        if (height != previous) skyline.push_back({x, height});
        previous = height;
    }
    return skyline;
}

int main() {
    const auto solve = [](vector<vector<int>> buildings) { return Solution().getSkyline(buildings); };
    CHECK_EQ(solve({{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}}),
             (vector<vector<int>>{{2, 10}, {3, 15}, {7, 12}, {12, 0}, {15, 10}, {20, 8}, {24, 0}}));
    CHECK_EQ(solve({{0, 2, 3}, {2, 5, 3}}), (vector<vector<int>>{{0, 3}, {5, 0}}));
    CHECK_EQ(solve({{0, INT_MAX, INT_MAX}}), (vector<vector<int>>{{0, INT_MAX}, {INT_MAX, 0}}));
    for (int round = 0; round < 3000; ++round) {
        vector<vector<int>> buildings(test::rand_int(1, 8));
        for (auto& b : buildings) {
            const int left = test::rand_int(0, 18);
            b = {left, test::rand_int(left + 1, 20), test::rand_int(1, 5)};
        }
        sort(buildings.begin(), buildings.end(), [](const auto& a, const auto& b) { return a[0] < b[0]; });
        CHECK_EQ(solve(buildings), brute(buildings, 20));
    }
    vector<vector<int>> nested;
    for (int i = 0; i < 10000; ++i) nested.push_back({i, 1000000 - i, i + 1});
    const double ms = test::elapsed_ms([&] { CHECK_EQ(static_cast<int>(solve(nested).size()), 20000); });
    CHECK_FAST(ms, 500);
    return test::finish("0218");
}
