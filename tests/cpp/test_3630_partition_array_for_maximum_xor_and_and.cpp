#include "test_util.h"

#include "../../C++/3630-partition-array-for-maximum-xor-and-and.cpp"

static long long solve(vector<int> nums) {
    return Solution().maximizeXorAndXor(nums);
}

int main() {
    CHECK_EQ(solve({2, 3}), 5LL);
    CHECK_EQ(solve({1, 3, 2}), 6LL);
    CHECK_EQ(solve({2, 3, 6, 7}), 15LL);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 7);
        const auto nums = test::rand_ints(n, 1, round % 2 ? 31 : 1000000000);
        int codes = 1;
        for (int i = 0; i < n; ++i) codes *= 3;
        long long expected = 0;
        for (int code = 0; code < codes; ++code) {
            long long a = 0, b = -1, c = 0;
            for (int i = 0, rest = code; i < n; ++i, rest /= 3) {
                if (rest % 3 == 0) a ^= nums[i];
                else if (rest % 3 == 1) b &= nums[i];
                else c ^= nums[i];
            }
            expected = max(expected, a + (b < 0 ? 0 : b) + c);
        }
        CHECK_EQ(solve(nums), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(test::rand_ints(19, 1, 1000000000)) > 0);
        vector<int> powers(19);
        for (int i = 0; i < 19; ++i) powers[i] = 1 << i;
        CHECK_EQ(solve(powers), (1LL << 19) - 1);
    }), 900);
    return test::finish("3630");
}
