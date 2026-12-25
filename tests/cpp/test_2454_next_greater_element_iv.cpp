#include "test_util.h"

#include "../../C++/2454-next-greater-element-iv.cpp"

static vector<int> solve(vector<int> nums) {
    return Solution().secondGreaterElement(nums);
}

int main() {
    CHECK_EQ(solve({2, 4, 0, 9, 6}), (vector<int>{9, 6, 6, -1, -1}));
    CHECK_EQ(solve({3, 3}), (vector<int>{-1, -1}));
    for (int round = 0; round < 1000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 0, 9);
        vector<int> expected;
        for (size_t i = 0; i < nums.size(); ++i) {
            int seen = 0, value = -1;
            for (size_t j = i + 1; j < nums.size() && seen < 2; ++j) {
                if (nums[j] > nums[i] && ++seen == 2) value = nums[j];
            }
            expected.push_back(value);
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("2454");
}
