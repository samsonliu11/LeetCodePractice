#include "test_util.h"
#include "../../C++/0055-jump-game.cpp"

static bool brute(const vector<int>& nums) {
    const int n = nums.size();
    vector<char> reachable(n, false);
    reachable[0] = true;
    for (int i = 0; i < n; ++i) {
        if (!reachable[i]) continue;
        for (int step = 1; step <= nums[i] && i + step < n; ++step) reachable[i + step] = true;
    }
    return reachable[n - 1];
}

static void check(vector<int> nums) {
    const bool expected = brute(nums);
    CHECK_EQ(Solution().canJump(nums), expected);
}

int main() {
    {
        vector<int> nums = {2, 3, 1, 1, 4};
        CHECK_EQ(Solution().canJump(nums), true);
    }
    {
        vector<int> nums = {3, 2, 1, 0, 4};
        CHECK_EQ(Solution().canJump(nums), false);
    }

    check({0});
    check({0, 1});
    check({1, 0});
    check({2, 0, 0});
    check({1, 1, 0, 1});
    check({100000, 0, 0, 0});

    for (int iter = 0; iter < 5000; ++iter) {
        vector<int> nums(test::rand_int(1, 30));
        for (int& x : nums) x = test::rand_int(0, 3);
        check(nums);
    }

    vector<int> ones(10000, 1);
    check(ones);
    ones[5000] = 0;
    check(ones);
    vector<int> large(10000);
    for (int& x : large) x = test::rand_int(0, 100000);
    check(large);

    return test::finish("0055");
}
