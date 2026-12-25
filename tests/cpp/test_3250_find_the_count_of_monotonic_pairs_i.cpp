#include "test_util.h"

#include "../../C++/3250-find-the-count-of-monotonic-pairs-i.cpp"

static int solve(vector<int> nums) {
    return Solution().countOfPairs(nums);
}

int main() {
    CHECK_EQ(solve({2, 3, 2}), 4);
    CHECK_EQ(solve({5, 5, 5, 5}), 126);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 7), 1, 9);
        vector<int> ways(10);
        for (int a = 0; a <= nums[0]; ++a) ways[a] = 1;
        for (size_t i = 1; i < nums.size(); ++i) {
            vector<int> next(10);
            for (int a = 0; a <= nums[i - 1]; ++a) {
                for (int b = a; b <= nums[i]; ++b) {
                    if (nums[i] - b <= nums[i - 1] - a) next[b] += ways[a];
                }
            }
            ways.swap(next);
        }
        CHECK_EQ(solve(nums), accumulate(ways.begin(), ways.end(), 0));
    }
    CHECK(solve(vector<int>(2000, 50)) > 0);
    return test::finish("3250");
}
