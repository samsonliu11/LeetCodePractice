#include "test_util.h"

#include "../../C++/1819-number-of-different-subsequences-gcds.cpp"

static int brute(const vector<int>& nums) {
    set<int> seen;
    for (int num : nums) {
        const set<int> before = seen;
        seen.insert(num);
        for (int value : before) seen.insert(gcd(value, num));
    }
    return static_cast<int>(seen.size());
}

int main() {
    const auto solve = [](vector<int> nums) {
        return Solution().countDifferentSubsequenceGCDs(nums);
    };
    CHECK_EQ(solve({6, 10, 3}), 5);
    CHECK_EQ(solve({5, 15, 40, 5, 6}), 7);
    for (int round = 0; round < 2000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 10), 1, test::rand_int(1, 60));
        CHECK_EQ(solve(nums), brute(nums));
    }
    vector<int> all(100000);
    for (int i = 0; i < 100000; ++i) all[i] = 2 * i + 2;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(all), 100000); }), 300);
    return test::finish("1819");
}
