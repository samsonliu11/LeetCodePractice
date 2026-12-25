#include "test_util.h"

#include "../../C++/1458-max-dot-product-of-two-subsequences.cpp"

static int brute(const vector<int>& a, const vector<int>& b) {
    int best = INT_MIN;
    for (int x = 1; x < 1 << a.size(); ++x) {
        for (int y = 1; y < 1 << b.size(); ++y) {
            if (bitset<8>(x).count() != bitset<8>(y).count()) continue;
            int product = 0;
            for (int i = 0, j = 0; x >> i; ++i, ++j) {
                while (x >> i && !(x >> i & 1)) ++i;
                while (y >> j && !(y >> j & 1)) ++j;
                if (x >> i) product += a[i] * b[j];
            }
            best = max(best, product);
        }
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> nums1, vector<int> nums2) {
        return Solution().maxDotProduct(nums1, nums2);
    };
    CHECK_EQ(solve({2, 1, -2, 5}, {3, 0, -6}), 18);
    CHECK_EQ(solve({3, -2}, {2, -6, 7}), 21);
    CHECK_EQ(solve({-1, -1}, {1, 1}), -1);
    for (int round = 0; round < 800; ++round) {
        const auto a = test::rand_ints(test::rand_int(1, 5), -6, 6);
        const auto b = test::rand_ints(test::rand_int(1, 5), -6, 6);
        CHECK_EQ(solve(a, b), brute(a, b));
    }
    CHECK_EQ(solve(vector<int>(500, 1000), vector<int>(500, -1000)), -1000000);
    CHECK_EQ(solve(vector<int>(500, -1000), vector<int>(500, -1000)), 500000000);
    return test::finish("1458");
}
