#include "test_util.h"

#include "../../C++/2916-subarrays-distinct-element-sum-of-squares-ii.cpp"

static int brute(const vector<int>& nums) {
    long long total = 0;
    for (size_t l = 0; l < nums.size(); ++l) {
        set<int> seen;
        for (size_t r = l; r < nums.size(); ++r) {
            seen.insert(nums[r]);
            total = (total + static_cast<long long>(seen.size()) * seen.size()) % 1000000007;
        }
    }
    return static_cast<int>(total);
}

int main() {
    const auto solve = [](vector<int> nums) { return Solution().sumCounts(nums); };
    CHECK_EQ(solve({1, 2, 1}), 15);
    CHECK_EQ(solve({2, 2}), 3);
    CHECK_EQ(solve({100000}), 1);
    for (int round = 0; round < 1500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 30), 1, test::rand_int(1, 30));
        CHECK_EQ(solve(nums), brute(nums));
    }
    // Distinct counts large enough to exercise the modulus.
    const auto medium = test::rand_ints(700, 1, 100000);
    CHECK_EQ(solve(medium), brute(medium));

    constexpr long long kSize = 100000, kMod = 1000000007;
    vector<int> distinct(kSize);
    iota(distinct.begin(), distinct.end(), 1);
    long long expected = 0;
    for (long long len = 1; len <= kSize; ++len) expected = (expected + len * len % kMod * (kSize - len + 1)) % kMod;
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(distinct), static_cast<int>(expected)); }), 200);
    CHECK_EQ(solve(vector<int>(kSize, 7)), static_cast<int>(kSize * (kSize + 1) / 2 % kMod));
    return test::finish("2916");
}
