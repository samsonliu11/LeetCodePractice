#include "test_util.h"

#include "../../C++/2218-maximum-value-of-k-coins-from-piles.cpp"

static int brute(const vector<vector<int>>& piles, size_t pile, int k) {
    if (pile == piles.size()) return k == 0 ? 0 : INT_MIN / 2;
    int best = brute(piles, pile + 1, k), value = 0;
    for (int taken = 1; taken <= min<int>(k, piles[pile].size()); ++taken) {
        value += piles[pile][taken - 1];
        best = max(best, value + brute(piles, pile + 1, k - taken));
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> piles, int k) {
        return Solution().maxValueOfCoins(piles, k);
    };
    CHECK_EQ(solve({{1, 100, 3}, {7, 8, 9}}, 2), 101);
    CHECK_EQ(solve({{100}, {100}, {100}, {100}, {100}, {100}, {1, 1, 1, 1, 1, 1, 700}}, 7), 706);
    for (int round = 0; round < 1000; ++round) {
        vector<vector<int>> piles(test::rand_int(1, 5));
        int coins = 0;
        for (auto& pile : piles) {
            pile = test::rand_ints(test::rand_int(1, 5), 1, 30);
            coins += pile.size();
        }
        const int k = test::rand_int(1, coins);
        CHECK_EQ(solve(piles, k), brute(piles, 0, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<vector<int>>(1000, {1, 100000}), 2000), 100001000);
        CHECK_EQ(solve({vector<int>(2000, 100000)}, 2000), 200000000);
    }), 200);
    return test::finish("2218");
}
