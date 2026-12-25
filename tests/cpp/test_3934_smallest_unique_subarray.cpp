#include "test_util.h"

#include "../../C++/3934-smallest-unique-subarray.cpp"

static int solve(vector<int> nums) {
    return Solution().smallestUniqueSubarray(nums);
}

int main() {
    CHECK_EQ(solve({3, 3, 3}), 3);
    CHECK_EQ(solve({2, 1, 2, 3, 3}), 1);
    CHECK_EQ(solve({1, 1, 2, 2, 1}), 2);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 14), 1, 3);
        map<vector<int>, int> count;
        for (auto i = nums.begin(); i != nums.end(); ++i) {
            for (auto j = i + 1; j != nums.end() + 1; ++j) ++count[{i, j}];
        }
        size_t expected = nums.size();
        for (const auto& [part, times] : count) {
            if (times == 1) expected = min(expected, part.size());
        }
        CHECK_EQ(solve(nums), static_cast<int>(expected));
    }
    CHECK_EQ(solve(vector<int>(100000, 1)), 100000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(100000, 1, 2)) > 0); }), 400);
    return test::finish("3934");
}
