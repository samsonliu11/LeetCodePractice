#include "test_util.h"

#include "../../C++/0982-triples-with-bitwise-and-equal-to-zero.cpp"

static int brute(const vector<int>& nums) {
    int count = 0;
    for (int a : nums)
        for (int b : nums)
            for (int c : nums) count += (a & b & c) == 0;
    return count;
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().countTriplets(nums); };
    CHECK_EQ(solve({2, 1, 3}), 12);
    CHECK_EQ(solve({0, 0, 0}), 27);
    CHECK_EQ(solve({65535}), 0);
    for (int round = 0; round < 150; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 20), 0, (1 << test::rand_int(1, 16)) - 1);
        CHECK_EQ(solve(nums), brute(nums));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(vector<int>(1000, 0)), 1000000000); }), 50);
    return test::finish("0982");
}
