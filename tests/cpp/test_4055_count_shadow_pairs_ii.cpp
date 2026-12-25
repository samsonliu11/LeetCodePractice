#include "test_util.h"

#include "../../C++/4055-count-shadow-pairs-ii.cpp"

static int solve(vector<int> nums) {
    return Solution().shadowPairs(nums);
}

int main() {
    CHECK_EQ(solve({3, 1, 4, 2, 5}), 5);
    CHECK_EQ(solve({6, 7, 8, 9}), 3);
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(3, 16), 1, round % 2 ? 6 : 40);
        int expected = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            for (size_t j = i + 1; j < nums.size(); ++j) {
                bool good = nums[i] < nums[j];
                for (size_t k = i + 1; k < j; ++k) good = good && !(nums[i] < nums[k] && nums[k] < nums[j]);
                expected += good;
            }
        }
        CHECK_EQ(solve(nums), expected);
    }
    vector<int> halves(50000, 1);
    fill(halves.begin() + 25000, halves.end(), 2);
    CHECK_EQ(solve(halves), 625000000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(50000, 1, 1000000000)) > 0); }), 200);
    return test::finish("4055");
}
