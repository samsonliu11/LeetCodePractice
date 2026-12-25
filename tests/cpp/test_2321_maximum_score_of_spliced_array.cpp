#include "test_util.h"

#include "../../C++/2321-maximum-score-of-spliced-array.cpp"

static int solve(vector<int> nums1, vector<int> nums2) {
    return Solution().maximumsSplicedArray(nums1, nums2);
}

int main() {
    CHECK_EQ(solve({60, 60, 60}, {10, 90, 10}), 210);
    CHECK_EQ(solve({20, 40, 20, 70, 30}, {50, 20, 50, 40, 20}), 220);
    CHECK_EQ(solve({7, 11, 13}, {1, 1, 1}), 31);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 9);
        const auto a = test::rand_ints(n, 1, 9), b = test::rand_ints(n, 1, 9);
        int best = max(accumulate(a.begin(), a.end(), 0), accumulate(b.begin(), b.end(), 0));
        for (int l = 0; l < n; ++l) {
            for (int r = l; r < n; ++r) {
                auto x = a, y = b;
                swap_ranges(x.begin() + l, x.begin() + r + 1, y.begin() + l);
                best = max({best, accumulate(x.begin(), x.end(), 0), accumulate(y.begin(), y.end(), 0)});
            }
        }
        CHECK_EQ(solve(a, b), best);
    }
    return test::finish("2321");
}
