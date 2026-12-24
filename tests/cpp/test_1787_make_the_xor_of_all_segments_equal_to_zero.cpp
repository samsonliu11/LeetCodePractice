#include "test_util.h"

#include "../../C++/1787-make-the-xor-of-all-segments-equal-to-zero.cpp"

static int brute(const vector<int>& nums, int k, int limit) {
    const int n = nums.size();
    int best = n;
    vector<int> trial(n);
    const function<void(int, int)> fill = [&](int i, int changed) {
        if (changed >= best) return;
        if (i >= k) {
            int x = 0;
            for (int j = i - k; j < i; ++j) x ^= trial[j];
            if (x) return;
        }
        if (i == n) {
            best = changed;
            return;
        }
        for (trial[i] = 0; trial[i] < limit; ++trial[i]) fill(i + 1, changed + (trial[i] != nums[i]));
    };
    fill(0, 0);
    return best;
}

int main() {
    const auto solve = [](vector<int> nums, int k) { return Solution().minChanges(nums, k); };
    CHECK_EQ(solve({1, 2, 0, 3, 0}, 1), 3);
    CHECK_EQ(solve({3, 4, 5, 2, 1, 7, 3, 4, 7}, 3), 3);
    CHECK_EQ(solve({1, 2, 4, 1, 2, 5, 1, 2, 6}, 3), 3);
    CHECK_EQ(solve({1023}, 1), 1);
    for (int round = 0; round < 400; ++round) {
        // Any optimum exists within the value range spanned by the input bits.
        const auto nums = test::rand_ints(test::rand_int(1, 7), 0, 7);
        const int k = test::rand_int(1, nums.size());
        CHECK_EQ(solve(nums, k), brute(nums, k, 8));
    }
    const auto large = test::rand_ints(2000, 0, 1023);
    CHECK_FAST(test::elapsed_ms([&] {
        for (int k : {1, 2, 1000, 2000}) solve(large, k);
    }), 100);
    return test::finish("1787");
}
