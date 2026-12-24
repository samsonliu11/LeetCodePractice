#include "test_util.h"

#include "../../C++/0363-max-sum-of-rectangle-no-larger-than-k.cpp"

static int brute(const vector<vector<int>>& m, int k) {
    const int rows = m.size(), cols = m[0].size();
    int best = INT_MIN;
    for (int top = 0; top < rows; ++top)
        for (int left = 0; left < cols; ++left)
            for (int bottom = top; bottom < rows; ++bottom)
                for (int right = left; right < cols; ++right) {
                    int sum = 0;
                    for (int r = top; r <= bottom; ++r) sum = accumulate(m[r].begin() + left, m[r].begin() + right + 1, sum);
                    if (sum <= k) best = max(best, sum);
                }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> matrix, int k) { return Solution().maxSumSubmatrix(matrix, k); };
    CHECK_EQ(solve({{1, 0, 1}, {0, -2, 3}}, 2), 2);
    CHECK_EQ(solve({{2, 2, -1}}, 3), 3);
    CHECK_EQ(solve({{-100}}, -100), -100);
    for (int round = 0; round < 2000; ++round) {
        const int limit = round % 2 ? 100 : 4;
        const auto matrix = test::rand_grid(test::rand_int(1, 5), test::rand_int(1, 5), -limit, limit);
        const int k = test::rand_int(-limit, 4 * limit), expected = brute(matrix, k);
        if (expected != INT_MIN) CHECK_EQ(solve(matrix, k), expected);
    }
    // Even entries with an odd bound prevent the exact-match exit.
    auto large = test::rand_grid(100, 100, -50, 50);
    for (auto& row : large)
        for (int& value : row) value *= 2;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(large, 1), 0); }), 1000);
    return test::finish("0363");
}
