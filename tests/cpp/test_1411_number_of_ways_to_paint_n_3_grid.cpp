#include "test_util.h"

#include "../../C++/1411-number-of-ways-to-paint-n-3-grid.cpp"

static int brute(int n) {
    // Column by cell: the last three colors form the whole frontier.
    map<array<int, 3>, long long> ways;
    ways[{3, 3, 3}] = 1;
    for (int cell = 0; cell < 3 * n; ++cell) {
        map<array<int, 3>, long long> next;
        for (const auto& [last, count] : ways) {
            for (int color = 0; color < 3; ++color) {
                if (color == last[0] || (cell % 3 != 0 && color == last[2])) continue;
                auto& slot = next[{last[1], last[2], color}];
                slot = (slot + count) % 1'000'000'007;
            }
        }
        ways = next;
    }
    long long total = 0;
    for (const auto& entry : ways) total += entry.second;
    return static_cast<int>(total % 1'000'000'007);
}

int main() {
    const auto solve = [](int n) { return Solution().numOfWays(n); };
    CHECK_EQ(solve(1), 12);
    CHECK_EQ(solve(5000), 30228214);
    for (int n = 1; n <= 60; ++n) CHECK_EQ(solve(n), brute(n));
    CHECK_EQ(solve(5000), 30228214);
    CHECK_EQ(brute(5000), 30228214);
    return test::finish("1411");
}
