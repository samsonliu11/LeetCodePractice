#include "test_util.h"

#include "../../C++/2382-maximum-segment-sum-after-removals.cpp"

static vector<long long> solve(vector<int> nums, vector<int> removeQueries) {
    return Solution().maximumSegmentSum(nums, removeQueries);
}

int main() {
    CHECK_EQ(solve({1, 2, 5, 6, 1}, {0, 3, 2, 4, 1}), (vector<long long>{14LL, 7LL, 2LL, 2LL, 0LL}));
    CHECK_EQ(solve({3, 2, 11, 1}, {3, 2, 1, 0}), (vector<long long>{16LL, 5LL, 3LL, 0LL}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 12);
        const auto nums = test::rand_ints(n, 1, 20);
        vector<int> queries(n);
        iota(queries.begin(), queries.end(), 0);
        shuffle(queries.begin(), queries.end(), test::rng());
        auto left = nums;
        vector<long long> expected;
        for (int q : queries) {
            left[q] = 0;
            long long best = 0, run = 0;
            for (int value : left) best = max(best, run = value ? run + value : 0);
            expected.push_back(best);
        }
        CHECK_EQ(solve(nums, queries), expected);
    }
    vector<int> order(100000);
    iota(order.begin(), order.end(), 0);
    CHECK(solve(vector<int>(100000, 1000000000), order)[0] == 99999000000000LL);
    return test::finish("2382");
}
