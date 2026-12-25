#include "test_util.h"

#include "../../C++/0887-super-egg-drop.cpp"

static int solve(int k, int n) {
    return Solution().superEggDrop(k, n);
}

int main() {
    CHECK_EQ(solve(1, 2), 2);
    CHECK_EQ(solve(2, 6), 3);
    CHECK_EQ(solve(3, 14), 4);
    vector<vector<int>> best(5, vector<int>(61));
    for (int e = 1; e < 5; ++e) {
        for (int n = 1; n <= 60; ++n) {
            best[e][n] = n;
            for (int x = 1; x <= n && e > 1; ++x) best[e][n] = min(best[e][n], 1 + max(best[e - 1][x - 1], best[e][n - x]));
            CHECK_EQ(solve(e, n), best[e][n]);
        }
    }
    CHECK_EQ(solve(1, 10000), 10000);
    CHECK_EQ(solve(100, 10000), 14);
    return test::finish("887");
}
