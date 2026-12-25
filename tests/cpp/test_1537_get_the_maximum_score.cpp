#include "test_util.h"

#include "../../C++/1537-get-the-maximum-score.cpp"

static int solve(vector<int> nums1, vector<int> nums2) {
    return Solution().maxSum(nums1, nums2);
}

static long long walk(const vector<int>& a, const vector<int>& b, size_t i) {
    if (i == a.size()) return 0;
    long long best = walk(a, b, i + 1);
    const auto it = lower_bound(b.begin(), b.end(), a[i]);
    if (it != b.end() && *it == a[i]) best = max(best, walk(b, a, static_cast<size_t>(it - b.begin()) + 1));
    return best + a[i];
}

int main() {
    CHECK_EQ(solve({2, 4, 5, 8, 10}, {4, 6, 8, 9}), 30);
    CHECK_EQ(solve({1, 3, 5, 7, 9}, {3, 5, 100}), 109);
    CHECK_EQ(solve({1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}), 40);
    for (int round = 0; round < 1000; ++round) {
        set<int> a, b;
        for (int i = test::rand_int(1, 8); i > 0; --i) a.insert(test::rand_int(1, 15));
        for (int i = test::rand_int(1, 8); i > 0; --i) b.insert(test::rand_int(1, 15));
        const vector<int> x(a.begin(), a.end()), y(b.begin(), b.end());
        CHECK_EQ(solve(x, y), static_cast<int>(max(walk(x, y, 0), walk(y, x, 0))));
    }
    vector<int> big(100000);
    for (int i = 0; i < 100000; ++i) big[i] = 9900001 + i;
    CHECK_EQ(solve(big, {1}), static_cast<int>((9900001LL + 10000000) * 50000 % 1000000007));
    return test::finish("1537");
}
