#include "test_util.h"

#include "../../C++/0801-minimum-swaps-to-make-sequences-increasing.cpp"

static int brute(const vector<int>& a, const vector<int>& b) {
    int best = INT_MAX;
    for (int mask = 0; mask < 1 << a.size(); ++mask) {
        bool rising = true;
        for (size_t i = 1; i < a.size(); ++i) {
            const bool now = mask >> i & 1, before = mask >> (i - 1) & 1;
            rising = rising && (before ? b : a)[i - 1] < (now ? b : a)[i] &&
                     (before ? a : b)[i - 1] < (now ? a : b)[i];
        }
        if (rising) best = min(best, static_cast<int>(bitset<16>(mask).count()));
    }
    return best;
}

static pair<vector<int>, vector<int>> random_case(int n, int gap) {
    vector<int> a(n), b(n);
    a[0] = test::rand_int(0, gap);
    b[0] = test::rand_int(0, gap);
    for (int i = 1; i < n; ++i) {
        a[i] = a[i - 1] + test::rand_int(1, gap);
        b[i] = b[i - 1] + test::rand_int(1, gap);
    }
    for (int i = 0; i < n; ++i) {
        if (test::rand_int(0, 1)) swap(a[i], b[i]);
    }
    return {a, b};
}

int main() {
    const auto solve = [](vector<int> nums1, vector<int> nums2) {
        return Solution().minSwap(nums1, nums2);
    };
    CHECK_EQ(solve({1, 3, 5, 4}, {1, 2, 3, 7}), 1);
    CHECK_EQ(solve({0, 3, 5, 8, 9}, {2, 1, 4, 6, 9}), 1);
    for (int round = 0; round < 2000; ++round) {
        const auto [a, b] = random_case(test::rand_int(2, 10), test::rand_int(1, 4));
        CHECK_EQ(solve(a, b), brute(a, b));
    }
    const auto large = random_case(100000, 2);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(large.first, large.second) <= 50000); }), 50);
    return test::finish("0801");
}
