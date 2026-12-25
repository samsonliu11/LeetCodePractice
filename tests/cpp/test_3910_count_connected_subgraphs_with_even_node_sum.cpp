#include "test_util.h"

#include "../../C++/3910-count-connected-subgraphs-with-even-node-sum.cpp"

static int solve(vector<int> nums, vector<vector<int>> edges) {
    return Solution().evenSumSubgraphs(nums, edges);
}

int main() {
    CHECK_EQ(solve({1, 0, 1}, {{0, 1}, {1, 2}}), 2);
    CHECK_EQ(solve({1}, {}), 0);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 8), density = test::rand_int(1, 5);
        const auto nums = test::rand_ints(n, 0, 1);
        vector<vector<int>> edges;
        for (int a = 0; a < n; ++a) {
            for (int b = a + 1; b < n; ++b) {
                if (test::rand_int(0, density) == 0) edges.push_back({a, b});
            }
        }
        int expected = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            int reached = mask & -mask, sum = 0;
            for (int pass = 0; pass < n; ++pass) {
                for (const auto& e : edges) {
                    const int pair = 1 << e[0] | 1 << e[1];
                    if ((pair & mask) == pair && (pair & reached)) reached |= pair;
                }
            }
            for (int v = 0; v < n; ++v) sum += mask >> v & 1 ? nums[v] : 0;
            expected += reached == mask && sum % 2 == 0;
        }
        CHECK_EQ(solve(nums, edges), expected);
    }
    vector<vector<int>> complete;
    for (int a = 0; a < 13; ++a) {
        for (int b = a + 1; b < 13; ++b) complete.push_back({a, b});
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(13, 1), complete), 4095); }), 50);
    return test::finish("3910");
}
