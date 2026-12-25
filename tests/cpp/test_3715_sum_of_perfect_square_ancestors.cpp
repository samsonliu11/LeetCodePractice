#include "test_util.h"

#include "../../C++/3715-sum-of-perfect-square-ancestors.cpp"

static long long solve(int n, vector<vector<int>> edges, vector<int> nums) {
    return Solution().sumOfAncestors(n, edges, nums);
}

int main() {
    CHECK_EQ(solve(3, {{0, 1}, {1, 2}}, {2, 8, 2}), 3LL);
    CHECK_EQ(solve(3, {{0, 1}, {0, 2}}, {1, 2, 4}), 1LL);
    CHECK_EQ(solve(4, {{0, 1}, {0, 2}, {1, 3}}, {1, 2, 9, 4}), 2LL);
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(1, 14);
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, 40));
        vector<vector<int>> edges;
        vector<int> parent(n, -1);
        long long expected = 0;
        for (int v = 1; v < n; ++v) {
            parent[v] = test::rand_int(max(0, v - 3), v - 1);
            edges.push_back({v, parent[v]});
            for (int a = parent[v]; a >= 0; a = parent[a]) {
                const int product = nums[v] * nums[a], root = static_cast<int>(lround(sqrt(product)));
                expected += root * root == product;
            }
        }
        CHECK_EQ(solve(n, edges, nums), expected);
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(100000, path, vector<int>(100000, 100000)), 4999950000LL);
    }), 100);
    return test::finish("3715");
}
