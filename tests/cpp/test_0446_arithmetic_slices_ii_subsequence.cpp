#include "test_util.h"

#include "../../C++/0446-arithmetic-slices-ii-subsequence.cpp"

static int brute(const vector<int>& nums) {
    int total = 0;
    for (int mask = 0; mask < 1 << nums.size(); ++mask) {
        vector<long long> chosen;
        for (size_t i = 0; i < nums.size(); ++i) {
            if (mask >> i & 1) chosen.push_back(nums[i]);
        }
        bool even = chosen.size() >= 3;
        for (size_t i = 2; i < chosen.size(); ++i) {
            even = even && chosen[i] - chosen[i - 1] == chosen[1] - chosen[0];
        }
        total += even;
    }
    return total;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().numberOfArithmeticSlices(nums); };
    CHECK_EQ(solve({2, 4, 6, 8, 10}), 7);
    CHECK_EQ(solve({7, 7, 7, 7, 7}), 16);
    CHECK_EQ(solve({INT_MIN, 0, INT_MAX, INT_MIN}), 0);
    for (int round = 0; round < 600; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 10), -4, 4);
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> squares(1000);
    for (int i = 0; i < 1000; ++i) squares[i] = i * i;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(squares) > 0);
        CHECK(solve(test::rand_ints(1000, INT_MIN, INT_MAX)) >= 0);
    }), 1500);
    return test::finish("0446");
}
