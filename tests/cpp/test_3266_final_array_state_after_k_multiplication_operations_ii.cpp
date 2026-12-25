#include "test_util.h"

#include "../../C++/3266-final-array-state-after-k-multiplication-operations-ii.cpp"

static vector<int> solve(vector<int> nums, int k, int multiplier) {
    return Solution().getFinalState(nums, k, multiplier);
}

int main() {
    CHECK_EQ(solve({2, 1, 3, 5, 6}, 5, 2), (vector<int>{8, 4, 6, 5, 6}));
    CHECK_EQ(solve({100000, 2000}, 2, 1000000), (vector<int>{999999307, 999999993}));
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 7), 1, round % 2 ? 9 : 100);
        const int k = test::rand_int(1, 40), multiplier = test::rand_int(1, 5);
        vector<__int128> values(nums.begin(), nums.end());
        for (int step = 0; step < k; ++step) *min_element(values.begin(), values.end()) *= multiplier;
        vector<int> expected;
        for (const __int128 x : values) expected.push_back(static_cast<int>(x % 1000000007));
        CHECK_EQ(solve(nums, k, multiplier), expected);
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(10000, 1, 1000000000), 1000000000, 2).size() == 10000); }), 100);
    return test::finish("3266");
}
