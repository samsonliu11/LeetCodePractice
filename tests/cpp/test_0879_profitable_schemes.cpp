#include "test_util.h"

#include "../../C++/0879-profitable-schemes.cpp"

static int brute(int n, int minProfit, const vector<int>& group, const vector<int>& profit) {
    int schemes = 0;
    for (int mask = 0; mask < (1 << group.size()); ++mask) {
        int members = 0, earned = 0;
        for (size_t i = 0; i < group.size(); ++i) {
            if (!(mask >> i & 1)) continue;
            members += group[i];
            earned += profit[i];
        }
        schemes += members <= n && earned >= minProfit;
    }
    return schemes;
}

int main() {
    const auto solve = [](int n, int minProfit, vector<int> group, vector<int> profit) {
        return Solution().profitableSchemes(n, minProfit, group, profit);
    };
    CHECK_EQ(solve(5, 3, {2, 2}, {2, 3}), 2);
    CHECK_EQ(solve(10, 5, {2, 3, 5}, {6, 7, 8}), 7);
    CHECK_EQ(solve(1, 0, {2}, {0}), 1);
    for (int round = 0; round < 1000; ++round) {
        const int crimes = test::rand_int(1, 9), n = test::rand_int(1, 20), goal = test::rand_int(0, 20);
        vector<int> group(crimes), profit(crimes);
        for (int& g : group) g = test::rand_int(1, 8);
        for (int& p : profit) p = test::rand_int(0, 8);
        CHECK_EQ(solve(n, goal, group, profit), brute(n, goal, group, profit));
    }
    // All 2^100 schemes qualify, which checks the modular reduction.
    long long power = 1;
    for (int i = 0; i < 100; ++i) power = power * 2 % 1000000007;
    CHECK_EQ(solve(100, 0, vector<int>(100, 1), vector<int>(100, 0)), static_cast<int>(power));
    return test::finish("0879");
}
