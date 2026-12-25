#include "test_util.h"

#include "../../C++/2426-number-of-pairs-satisfying-inequality.cpp"

static long long brute(const vector<int>& a, const vector<int>& b, int diff) {
    long long pairs = 0;
    for (size_t j = 0; j < a.size(); ++j) {
        for (size_t i = 0; i < j; ++i) pairs += a[i] - a[j] <= b[i] - b[j] + diff;
    }
    return pairs;
}

int main() {
    const auto solve = [](vector<int> nums1, vector<int> nums2, int diff) {
        return Solution().numberOfPairs(nums1, nums2, diff);
    };
    CHECK_EQ(solve({3, 2, 5}, {2, 2, 1}, 1), 3LL);
    CHECK_EQ(solve({3, -1}, {-2, 2}, -1), 0LL);
    for (int round = 0; round < 3000; ++round) {
        const int n = test::rand_int(2, 15), top = round % 2 ? 6 : 10000;
        const auto a = test::rand_ints(n, -top, top), b = test::rand_ints(n, -top, top);
        const int diff = test::rand_int(-top, top);
        CHECK_EQ(solve(a, b, diff), brute(a, b, diff));
    }
    const vector<int> low(100000, -10000), high(100000, 10000);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(low, high, 10000), 4999950000LL);
        CHECK_EQ(solve(high, low, -10000), 0LL);
    }), 200);
    return test::finish("2426");
}
