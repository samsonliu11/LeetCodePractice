#include "test_util.h"

#include "../../C++/3897-maximum-value-of-concatenated-binary-segments.cpp"

static int solve(vector<int> nums1, vector<int> nums0) {
    return Solution().maxValue(nums1, nums0);
}

int main() {
    CHECK_EQ(solve({1, 2}, {1, 0}), 14);
    CHECK_EQ(solve({3, 1}, {0, 3}), 120);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 6);
        vector<int> ones, zeros, p(n);
        for (int i = 0; i < n; ++i) {
            ones.push_back(test::rand_int(0, 3));
            zeros.push_back(test::rand_int(ones.back() ? 0 : 1, 3));
        }
        iota(p.begin(), p.end(), 0);
        string best;
        do {
            string s;
            for (int i : p) s += string(ones[i], '1') + string(zeros[i], '0');
            best = max(best, s);
        } while (next_permutation(p.begin(), p.end()));
        long long expected = 0;
        for (char c : best) expected = (2 * expected + c - '0') % 1000000007;
        CHECK_EQ(solve(ones, zeros), static_cast<int>(expected));
    }
    return test::finish("3897");
}
