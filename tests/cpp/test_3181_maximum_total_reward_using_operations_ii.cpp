#include "test_util.h"

#include "../../C++/3181-maximum-total-reward-using-operations-ii.cpp"

static int solve(vector<int> rewardValues) {
    return Solution().maxTotalReward(rewardValues);
}

int main() {
    CHECK_EQ(solve({1, 1, 3, 3}), 4);
    CHECK_EQ(solve({1, 6, 4, 3, 2}), 11);
    for (int round = 0; round < 1500; ++round) {
        auto values = test::rand_ints(test::rand_int(1, 10), 1, round % 2 ? 12 : 200);
        const auto given = values;
        sort(values.begin(), values.end());
        set<int> totals{0};
        for (int v : values) {
            vector<int> more;
            for (int x : totals) {
                if (x < v) more.push_back(x + v);
            }
            totals.insert(more.begin(), more.end());
        }
        CHECK_EQ(solve(given), *totals.rbegin());
    }
    vector<int> all(50000);
    iota(all.begin(), all.end(), 1);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(all), 99999); }), 100);
    return test::finish("3181");
}
