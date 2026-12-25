#include "test_util.h"

#include "../../C++/2709-greatest-common-divisor-traversal.cpp"

static bool solve(vector<int> nums) {
    return Solution().canTraverseAllPairs(nums);
}

int main() {
    CHECK_EQ(solve({2, 3, 6}), true);
    CHECK_EQ(solve({3, 9, 5}), false);
    CHECK_EQ(solve({4, 3, 12, 8}), true);
    int connected = 0;
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 7), 1, test::rand_int(2, 60));
        vector<bool> seen(nums.size());
        vector<size_t> stack{0};
        seen[0] = true;
        for (size_t i = 0; i < stack.size(); ++i) {
            for (size_t j = 0; j < nums.size(); ++j) {
                if (seen[j] || gcd(nums[stack[i]], nums[j]) == 1) continue;
                seen[j] = true;
                stack.push_back(j);
            }
        }
        connected += stack.size() == nums.size();
        CHECK_EQ(solve(nums), stack.size() == nums.size());
    }
    CHECK(connected > 300 && connected < 2700);
    vector<int> wide(100000);
    for (int i = 0; i < 100000; ++i) wide[i] = 100000 - i % 49999 * 2;
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(wide)); }), 200);
    return test::finish("2709");
}
