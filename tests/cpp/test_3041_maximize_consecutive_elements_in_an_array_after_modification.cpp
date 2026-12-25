#include "test_util.h"

#include "../../C++/3041-maximize-consecutive-elements-in-an-array-after-modification.cpp"

static int solve(vector<int> nums) {
    return Solution().maxSelectedElements(nums);
}

int main() {
    CHECK_EQ(solve({2, 1, 5, 1, 1}), 3);
    CHECK_EQ(solve({1, 4, 7, 10}), 1);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 9);
        const auto nums = test::rand_ints(n, 1, 9);
        int best = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            set<int> values;
            for (int i = 0; i < n; ++i) values.insert(nums[i] + (mask >> i & 1));
            for (int start : values) {
                int length = 0;
                while (values.count(start + length)) ++length;
                best = max(best, length);
            }
        }
        CHECK_EQ(solve(nums), best);
    }
    return test::finish("3041");
}
