#include "test_util.h"

#include "../../C++/2902-count-of-sub-multisets-with-bounded-sum.cpp"

static int solve(vector<int> nums, int l, int r) {
    return Solution().countSubMultisets(nums, l, r);
}

int main() {
    CHECK_EQ(solve({1, 2, 2, 3}, 6, 6), 1);
    CHECK_EQ(solve({2, 1, 4, 2, 7}, 1, 5), 7);
    CHECK_EQ(solve({1, 2, 1, 3, 5, 2}, 3, 5), 9);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(1, 9);
        const auto nums = test::rand_ints(n, 0, 5);
        const int r = test::rand_int(0, 50), l = test::rand_int(0, r);
        set<vector<int>> seen;
        for (int mask = 0; mask < 1 << n; ++mask) {
            vector<int> part;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part.push_back(nums[i]);
            }
            sort(part.begin(), part.end());
            const int sum = accumulate(part.begin(), part.end(), 0);
            if (l <= sum && sum <= r) seen.insert(part);
        }
        CHECK_EQ(solve(nums, l, r), static_cast<int>(seen.size()));
    }
    vector<int> many;
    for (int x = 1; x < 200; ++x) many.push_back(x);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(many, 0, 20000) >= 0); }), 200);
    return test::finish("2902");
}
