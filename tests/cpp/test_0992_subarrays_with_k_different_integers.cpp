#include "test_util.h"

#include "../../C++/0992-subarrays-with-k-different-integers.cpp"

static int brute(const vector<int>& nums, int k) {
    int total = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        set<int> kinds;
        for (size_t j = i; j < nums.size(); ++j) {
            kinds.insert(nums[j]);
            total += static_cast<int>(kinds.size()) == k;
        }
    }
    return total;
}

int main() {
    const auto solve = [](vector<int> nums, int k) {
        return Solution().subarraysWithKDistinct(nums, k);
    };
    CHECK_EQ(solve({1, 2, 1, 2, 3}, 2), 7);
    CHECK_EQ(solve({1, 2, 1, 3, 4}, 3), 3);
    for (int round = 0; round < 3000; ++round) {
        const int n = test::rand_int(1, 12);
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, n));
        const int k = test::rand_int(1, n);
        CHECK_EQ(solve(nums, k), brute(nums, k));
    }
    CHECK_EQ(solve(vector<int>(20000, 1), 1), 200010000);
    return test::finish("0992");
}
