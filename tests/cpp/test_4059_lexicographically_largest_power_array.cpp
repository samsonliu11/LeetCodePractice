#include "test_util.h"

#include "../../C++/4059-lexicographically-largest-power-array.cpp"

static vector<int> solve(vector<int> nums) {
    return Solution().largestPower(nums);
}

int main() {
    CHECK_EQ(solve({7, 5}), (vector<int>{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 1, 2}));
    CHECK_EQ(solve({3, 1, 7}), (vector<int>{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3}));
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 6);
        auto nums = test::rand_ints(n, 0, round % 2 ? 15 : 32767);
        if (round % 3 == 0) {
            for (int& x : nums) x |= 5;
        }
        const auto given = nums;
        sort(nums.begin(), nums.end());
        vector<int> expected;
        do {
            vector<int> power;
            for (int bit = 14; bit >= 0; --bit) {
                int j = 0;
                while (j < n && nums[j] >> bit & 1) ++j;
                power.push_back(j);
            }
            expected = max(expected, power);
        } while (next_permutation(nums.begin(), nums.end()));
        CHECK_EQ(solve(given), expected);
    }
    return test::finish("4059");
}
