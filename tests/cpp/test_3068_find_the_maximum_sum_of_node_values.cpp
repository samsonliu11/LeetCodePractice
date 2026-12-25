#include "test_util.h"

#include "../../C++/3068-find-the-maximum-sum-of-node-values.cpp"

static long long solve(vector<int> nums, int k, vector<vector<int>> edges) {
    return Solution().maximumValueSum(nums, k, edges);
}

int main() {
    CHECK_EQ(solve({1, 2, 1}, 3, {{0, 1}, {0, 2}}), 6LL);
    CHECK_EQ(solve({2, 3}, 7, {{0, 1}}), 9LL);
    CHECK_EQ(solve({7, 7, 7, 7, 7, 7}, 3, {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}}), 42LL);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(2, 9), k = test::rand_int(1, 40);
        const auto nums = test::rand_ints(n, 0, 40);
        vector<vector<int>> edges;
        for (int v = 1; v < n; ++v) edges.push_back({v, test::rand_int(0, v - 1)});
        long long best = 0;
        // Every combination of edges, as repeating an edge cancels out.
        for (int mask = 0; mask < 1 << (n - 1); ++mask) {
            auto values = nums;
            for (int e = 0; e + 1 < n; ++e) {
                if (mask >> e & 1) values[edges[e][0]] ^= k, values[edges[e][1]] ^= k;
            }
            best = max(best, accumulate(values.begin(), values.end(), 0LL));
        }
        CHECK_EQ(solve(nums, k, edges), best);
    }
    return test::finish("3068");
}
