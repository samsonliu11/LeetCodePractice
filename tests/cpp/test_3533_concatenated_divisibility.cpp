#include "test_util.h"

#include "../../C++/3533-concatenated-divisibility.cpp"

static vector<int> solve(vector<int> nums, int k) {
    return Solution().concatenatedDivisibility(nums, k);
}

int main() {
    CHECK_EQ(solve({3, 12, 45}, 5), (vector<int>{3, 12, 45}));
    CHECK_EQ(solve({10, 5}, 10), (vector<int>{5, 10}));
    CHECK_EQ(solve({1, 2, 3}, 5), (vector<int>{}));
    int possible = 0;
    for (int round = 0; round < 500; ++round) {
        auto nums = test::rand_ints(test::rand_int(1, 6), 1, round % 2 ? 30 : 3000);
        const int k = test::rand_int(1, 100);
        const auto given = nums;
        sort(nums.begin(), nums.end());
        vector<int> expected;
        do {
            string joined;
            for (int x : nums) joined += to_string(x);
            int rest = 0;
            for (char c : joined) rest = (rest * 10 + c - '0') % k;
            if (!rest) expected = nums;
        } while (expected.empty() && next_permutation(nums.begin(), nums.end()));
        possible += !expected.empty();
        CHECK_EQ(solve(given, k), expected);
    }
    CHECK(possible > 100);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(13, 1, 100000), 97).size() == 13); }), 200);
    return test::finish("3533");
}
