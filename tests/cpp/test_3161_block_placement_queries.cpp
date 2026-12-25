#include "test_util.h"

#include "../../C++/3161-block-placement-queries.cpp"

static vector<bool> solve(vector<vector<int>> queries) {
    return Solution().getResults(queries);
}

int main() {
    CHECK_EQ(solve({{1, 2}, {2, 3, 3}, {2, 3, 1}, {2, 2, 2}}), (vector<bool>{false, true, true}));
    CHECK_EQ(solve({{1, 7}, {2, 7, 6}, {1, 2}, {2, 7, 5}, {2, 7, 6}}), (vector<bool>{true, true, false}));
    for (int round = 0; round < 2000; ++round) {
        const int span = test::rand_int(2, 18);
        vector<vector<int>> queries;
        set<int> walls{0};
        vector<bool> expected;
        for (int i = 0; i < 25; ++i) {
            const int x = test::rand_int(1, span), size = test::rand_int(1, span);
            if (test::rand_int(0, 1)) {
                if (walls.insert(x).second) queries.push_back({1, x});
                continue;
            }
            queries.push_back({2, x, size});
            bool fits = false;
            for (int start = 0; start + size <= x; ++start) {
                const auto wall = walls.upper_bound(start);
                fits = fits || wall == walls.end() || *wall >= start + size;
            }
            expected.push_back(fits);
        }
        if (!expected.empty()) CHECK_EQ(solve(queries), expected);
    }
    vector<vector<int>> many;
    for (int i = 1; i <= 50000; ++i) many.insert(many.end(), {{1, i}, {2, 50000, 50000 - i}, {2, 50000, 50000 - i + 1}});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(many).size() == 100000); }), 150);
    return test::finish("3161");
}
