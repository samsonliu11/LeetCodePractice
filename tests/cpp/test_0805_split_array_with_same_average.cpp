#include "test_util.h"
#include "../../C++/0805-split-array-with-same-average.cpp"

static bool brute(const vector<int>& nums) {
    const int n = nums.size();
    long long total = 0;
    for (int x : nums) total += x;
    for (int mask = 1; mask < (1 << n) - 1; ++mask) {
        long long sum = 0;
        int count = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) sum += nums[i], ++count;
        if (sum * n == total * count) return true;
    }
    return false;
}

int main() {
    vector<int> a = {1, 2, 3, 4, 5, 6, 7, 8};
    CHECK_EQ(Solution().splitArraySameAverage(a), true);
    vector<int> b = {3, 1};
    CHECK_EQ(Solution().splitArraySameAverage(b), false);

    vector<int> single = {5};
    CHECK_EQ(Solution().splitArraySameAverage(single), false);
    vector<int> zeros = {0, 0};
    CHECK_EQ(Solution().splitArraySameAverage(zeros), true);
    vector<int> same(30, 10000);
    CHECK_EQ(Solution().splitArraySameAverage(same), true);
    vector<int> odd = {0, 10000, 0};
    CHECK_EQ(Solution().splitArraySameAverage(odd), false);

    for (int iter = 0; iter < 3000; ++iter) {
        const int n = test::rand_int(1, 12);
        const int hi = test::rand_int(0, 1) ? 10 : 10000;
        vector<int> nums(n);
        for (int& x : nums) x = test::rand_int(0, hi);
        auto copy = nums;
        CHECK_EQ(Solution().splitArraySameAverage(copy), brute(nums));
    }

    vector<int> hard(30);
    for (int i = 0; i < 29; ++i) hard[i] = 10000 - i * 7;
    hard[29] = 1;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 20; ++rep) {
            auto copy = hard;
            Solution().splitArraySameAverage(copy);
            vector<int> powers = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192};
            CHECK_EQ(Solution().splitArraySameAverage(powers), false);
        }
    });
    CHECK_FAST(ms, 5000);

    return test::finish("0805");
}
