#include "test_util.h"

#include "../../C++/1439-find-the-kth-smallest-sum-of-a-matrix-with-sorted-rows.cpp"

static vector<int> brute(const vector<vector<int>>& mat) {
    vector<int> sums{0};
    for (const auto& row : mat) {
        vector<int> next;
        for (int sum : sums)
            for (int value : row) next.push_back(sum + value);
        sums = next;
    }
    sort(sums.begin(), sums.end());
    return sums;
}

int main() {
    const auto solve = [](vector<vector<int>> mat, int k) { return Solution().kthSmallest(mat, k); };
    CHECK_EQ(solve({{1, 3, 11}, {2, 4, 6}}, 5), 7);
    CHECK_EQ(solve({{1, 3, 11}, {2, 4, 6}}, 9), 17);
    CHECK_EQ(solve({{1, 10, 10}, {1, 4, 5}, {2, 3, 6}}, 7), 9);
    CHECK_EQ(solve({{5000}}, 1), 5000);
    for (int round = 0; round < 500; ++round) {
        auto mat = test::rand_grid(test::rand_int(1, 4), test::rand_int(1, 5), 1, round % 2 ? 6 : 5000);
        for (auto& row : mat) sort(row.begin(), row.end());
        const auto sums = brute(mat);
        for (int k = 1; k <= min<int>(200, sums.size()); k += test::rand_int(1, 9)) CHECK_EQ(solve(mat, k), sums[k - 1]);
    }
    auto large = test::rand_grid(40, 40, 1, 5000);
    for (auto& row : large) sort(row.begin(), row.end());
    CHECK_FAST(test::elapsed_ms([&] { solve(large, 200); }), 50);
    return test::finish("1439");
}
