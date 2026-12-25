#include "test_util.h"

#include "../../C++/4013-count-subarrays-with-even-odd-ratio-ii.cpp"

static long long solve(vector<int> nums, int a, int b) {
    return Solution().countRatioSubarrays(nums, a, b);
}

int main() {
    CHECK_EQ(solve({1, 2, 1, 2}, 3, 2), 7LL);
    CHECK_EQ(solve({2, 2, 1}, 2, 1), 3LL);
    CHECK_EQ(solve({2, 2, 2}, 1, 1), 0LL);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 12), 1, 9);
        const int a = test::rand_int(1, 6), b = test::rand_int(1, 6);
        long long expected = 0;
        for (size_t l = 0; l < nums.size(); ++l) {
            int even = 0, odd = 0;
            for (size_t r = l; r < nums.size(); ++r) {
                ++(nums[r] % 2 ? odd : even);
                expected += odd && even * b <= a * odd;
            }
        }
        CHECK_EQ(solve(nums, a, b), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 1), 1000000000, 1), 5000050000LL);
        CHECK_EQ(solve(vector<int>(100000, 2), 1, 1000000000), 0LL);
    }), 100);
    return test::finish("4013");
}
