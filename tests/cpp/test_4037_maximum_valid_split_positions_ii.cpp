#include "test_util.h"

#include "../../C++/4037-maximum-valid-split-positions-ii.cpp"

static int solve(vector<int> nums) {
    return Solution().maxValidSplits(nums);
}

static int splits(const vector<int>& v) {
    int total = 0;
    for (size_t i = 1; i < v.size(); ++i) {
        int a = 0, b = 0;
        for (size_t j = 0; j < v.size(); ++j) (j < i ? a : b) = gcd(j < i ? a : b, v[j]);
        total += a == b;
    }
    return total;
}

int main() {
    CHECK_EQ(solve({10, 30, 15, 10}), 2);
    CHECK_EQ(solve({2, 10, 14}), 1);
    CHECK_EQ(solve({2, 4}), 0);
    for (int round = 0; round < 4000; ++round) {
        const vector<int> pool{1, 2, 3, 4, 6, 6, 12, 12, 24, 30};
        vector<int> nums(test::rand_int(2, 9));
        for (int& x : nums) x = pool[test::rand_int(round % 2 ? 0 : 3, 9)];
        int expected = splits(nums);
        for (size_t i = 0; i < nums.size(); ++i) {
            auto rest = nums;
            rest.erase(rest.begin() + static_cast<long>(i));
            expected = max(expected, splits(rest));
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(100000, 1000000000)), 99999); }), 150);
    return test::finish("4037");
}
