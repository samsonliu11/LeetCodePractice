#include "test_util.h"

#include "../../C++/1735-count-ways-to-make-array-with-product.cpp"

static int brute(int n, int k) {
    if (n == 1) return 1;
    int ways = 0;
    for (int first = 1; first <= k; ++first) {
        if (k % first == 0) ways += brute(n - 1, k / first);
    }
    return ways;
}

int main() {
    const auto solve = [](vector<vector<int>> queries) {
        return Solution().waysToFillArray(queries);
    };
    CHECK_EQ(solve({{2, 6}, {5, 1}, {73, 660}}), (vector<int>{4, 1, 50734910}));
    CHECK_EQ(solve({{1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}}), (vector<int>{1, 2, 3, 10, 5}));
    vector<vector<int>> queries;
    vector<int> expected;
    for (int n = 1; n <= 5; ++n) {
        for (int k = 1; k <= 100; ++k) {
            queries.push_back({n, k});
            expected.push_back(brute(n, k));
        }
    }
    CHECK_EQ(solve(queries), expected);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<vector<int>>(10000, {10000, 9973})), vector<int>(10000, 10000));
        CHECK(solve({{10000, 8192}})[0] > 0);
    }), 200);
    return test::finish("1735");
}
