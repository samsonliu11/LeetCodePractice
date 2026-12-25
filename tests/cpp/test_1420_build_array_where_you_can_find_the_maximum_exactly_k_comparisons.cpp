#include "test_util.h"

#include "../../C++/1420-build-array-where-you-can-find-the-maximum-exactly-k-comparisons.cpp"

static map<int, int> brute(int n, int m) {
    map<int, int> count;
    vector<int> arr(n, 1);
    while (true) {
        int highest = 0, cost = 0;
        for (int value : arr) {
            if (value > highest) {
                highest = value;
                ++cost;
            }
        }
        ++count[cost];
        int i = 0;
        while (i < n && arr[i] == m) arr[i++] = 1;
        if (i == n) return count;
        ++arr[i];
    }
}

int main() {
    const auto solve = [](int n, int m, int k) { return Solution().numOfArrays(n, m, k); };
    CHECK_EQ(solve(2, 3, 1), 6);
    CHECK_EQ(solve(5, 2, 3), 0);
    CHECK_EQ(solve(9, 1, 1), 1);
    for (int n = 1; n <= 5; ++n) {
        for (int m = 1; m <= 5; ++m) {
            auto expected = brute(n, m);
            for (int k = 0; k <= n; ++k) CHECK_EQ(solve(n, m, k), expected[k]);
        }
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(50, 100, 50) > 0); }), 50);
    return test::finish("1420");
}
