#include "test_util.h"

#include "../../C++/2412-minimum-money-required-before-transactions.cpp"

static long long solve(vector<vector<int>> transactions) {
    return Solution().minimumMoney(transactions);
}

int main() {
    CHECK_EQ(solve({{2, 1}, {5, 0}, {4, 2}}), 10LL);
    CHECK_EQ(solve({{3, 0}, {0, 3}}), 3LL);
    for (int round = 0; round < 600; ++round) {
        vector<vector<int>> items(test::rand_int(1, 6));
        for (auto& item : items) item = test::rand_ints(2, 0, 9);
        sort(items.begin(), items.end());
        long long expected = 0;
        do {
            long long spent = 0;
            for (const auto& item : items) {
                expected = max(expected, spent + item[0]);
                spent += item[0] - item[1];
            }
        } while (next_permutation(items.begin(), items.end()));
        CHECK_EQ(solve(items), expected);
    }
    CHECK_EQ(solve(vector<vector<int>>(100000, {1000000000, 0})), 100000000000000LL);
    return test::finish("2412");
}
