#include "test_util.h"

#include "../../C++/3721-longest-balanced-subarray-ii.cpp"

static int solve(vector<int> nums) {
    return Solution().longestBalanced(nums);
}

int main() {
    CHECK_EQ(solve({2, 5, 4, 3}), 4);
    CHECK_EQ(solve({3, 2, 2, 5, 4}), 5);
    CHECK_EQ(solve({1, 2, 3, 2}), 3);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 16), 1, 9);
        int expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            set<int> seen[2];
            for (size_t j = i; j < nums.size(); ++j) {
                seen[nums[j] % 2].insert(nums[j]);
                if (seen[0].size() == seen[1].size()) expected = max(expected, static_cast<int>(j - i + 1));
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(100000, 1, 100000)) > 0); }), 500);
    return test::finish("3721");
}
