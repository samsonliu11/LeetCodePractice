#include "test_util.h"

#include "../../C++/0123-best-time-to-buy-and-sell-stock-iii.cpp"

static int brute(const vector<int>& prices, size_t day, int trades, bool holding) {
    if (day == prices.size() || trades == 0) return 0;
    const int wait = brute(prices, day + 1, trades, holding);
    if (holding) return max(wait, prices[day] + brute(prices, day + 1, trades - 1, false));
    return max(wait, brute(prices, day + 1, trades, true) - prices[day]);
}

int main() {
    const auto solve = [](vector<int> prices) { return Solution().maxProfit(prices); };
    CHECK_EQ(solve({3, 3, 5, 0, 0, 3, 1, 4}), 6);
    CHECK_EQ(solve({1, 2, 3, 4, 5}), 4);
    CHECK_EQ(solve({7, 6, 4, 3, 1}), 0);
    for (int round = 0; round < 1500; ++round) {
        const auto prices = test::rand_ints(test::rand_int(1, 12), 0, 10);
        CHECK_EQ(solve(prices), brute(prices, 0, 2, false));
    }
    vector<int> saw(100000);
    for (int i = 0; i < 100000; ++i) saw[i] = i % 2 * 100000;
    CHECK_EQ(solve(saw), 200000);
    return test::finish("0123");
}
