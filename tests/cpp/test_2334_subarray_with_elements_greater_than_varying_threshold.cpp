#include "test_util.h"

#include "../../C++/2334-subarray-with-elements-greater-than-varying-threshold.cpp"

static set<int> brute(const vector<int>& nums, int threshold) {
    set<int> sizes;
    for (size_t l = 0; l < nums.size(); ++l) {
        long long low = LLONG_MAX;
        for (size_t r = l; r < nums.size(); ++r) {
            low = min<long long>(low, nums[r]);
            const int size = static_cast<int>(r - l + 1);
            if (low * size > threshold) sizes.insert(size);
        }
    }
    return sizes;
}

int main() {
    const auto solve = [](vector<int> nums, int threshold) {
        return Solution().validSubarraySize(nums, threshold);
    };
    CHECK_EQ(solve({1, 3, 4, 3, 1}, 6), 3);
    const vector<int> second{6, 5, 6, 5, 8};
    CHECK(brute(second, 7).count(solve(second, 7)));
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 10), 1, 9);
        const int threshold = test::rand_int(1, 40), size = solve(nums, threshold);
        const auto valid = brute(nums, threshold);
        CHECK(valid.empty() ? size == -1 : valid.count(size) == 1);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 1), 1000000000), -1);
        // Every length from two upwards is valid here.
        CHECK(solve(vector<int>(100000, 1000000000), 1000000000) >= 2);
    }), 100);
    return test::finish("2334");
}
