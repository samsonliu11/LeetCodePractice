#include "test_util.h"

#include "../../C++/3562-maximum-profit-from-trading-stocks-with-discounts.cpp"

static int solve(int n, vector<int> present, vector<int> future, vector<vector<int>> hierarchy, int budget) {
    return Solution().maxProfit(n, present, future, hierarchy, budget);
}

int main() {
    CHECK_EQ(solve(2, {1, 2}, {4, 3}, {{1, 2}}, 3), 5);
    CHECK_EQ(solve(2, {3, 4}, {5, 8}, {{1, 2}}, 4), 4);
    CHECK_EQ(solve(3, {4, 6, 8}, {7, 9, 11}, {{1, 2}, {1, 3}}, 10), 10);
    CHECK_EQ(solve(3, {5, 2, 3}, {8, 5, 6}, {{1, 2}, {2, 3}}, 7), 12);
    for (int round = 0; round < 1200; ++round) {
        const int n = test::rand_int(1, 9), budget = test::rand_int(1, 25);
        const auto present = test::rand_ints(n, 1, 12), future = test::rand_ints(n, 1, 15);
        vector<vector<int>> links;
        vector<int> boss(n, -1);
        for (int v = 1; v < n; ++v) links.push_back({(boss[v] = test::rand_int(0, v - 1)) + 1, v + 1});
        int best = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            int spent = 0, profit = 0;
            for (int v = 0; v < n; ++v) {
                if (!(mask >> v & 1)) continue;
                const int price = v && (mask >> boss[v] & 1) ? present[v] / 2 : present[v];
                spent += price;
                profit += future[v] - price;
            }
            if (spent <= budget) best = max(best, profit);
        }
        CHECK_EQ(solve(n, present, future, links, budget), best);
    }
    vector<vector<int>> chain;
    for (int v = 1; v < 160; ++v) chain.push_back({v, v + 1});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(160, vector<int>(160, 1), vector<int>(160, 50), chain, 160), 7999);
    }), 100);
    return test::finish("3562");
}
