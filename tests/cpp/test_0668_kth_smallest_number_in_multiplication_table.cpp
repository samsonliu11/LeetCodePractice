#include "test_util.h"

#include "../../C++/0668-kth-smallest-number-in-multiplication-table.cpp"

int main() {
    const auto solve = [](int m, int n, int k) { return Solution().findKthNumber(m, n, k); };
    CHECK_EQ(solve(3, 3, 5), 3);
    CHECK_EQ(solve(2, 3, 6), 6);
    CHECK_EQ(solve(1, 1, 1), 1);
    for (int m = 1; m <= 12; ++m)
        for (int n = 1; n <= 12; ++n) {
            vector<int> table;
            for (int i = 1; i <= m; ++i)
                for (int j = 1; j <= n; ++j) table.push_back(i * j);
            sort(table.begin(), table.end());
            for (size_t k = 1; k <= table.size(); ++k) CHECK_EQ(solve(m, n, k), table[k - 1]);
        }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(30000, 30000, 900000000), 900000000);
        CHECK_EQ(solve(1, 30000, 12345), 12345);
        solve(30000, 30000, 450000000);
    }), 50);
    return test::finish("0668");
}
