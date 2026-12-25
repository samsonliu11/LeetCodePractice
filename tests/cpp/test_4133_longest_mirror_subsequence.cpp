#include "test_util.h"

#include "../../C++/4133-longest-mirror-subsequence.cpp"

static int solve(vector<int> nums) {
    return Solution().longestMirrorSubsequence(nums);
}

int main() {
    CHECK_EQ(solve({4, -5, 9, 2, 3, -4}), 5);
    CHECK_EQ(solve({1, 2, 1, 2}), 4);
    CHECK_EQ(solve({1, 2, 3}), 1);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 10);
        const auto nums = test::rand_ints(n, -20, 20);
        size_t best = 0;
        for (int mask = 1; mask < 1 << n; ++mask) {
            vector<int> part;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part.push_back(nums[i]);
            }
            const auto half = static_cast<long>(part.size() / 2);
            if (accumulate(part.begin(), part.begin() + half, 0) == accumulate(part.end() - half, part.end(), 0)) best = max(best, part.size());
        }
        CHECK_EQ(solve(nums), static_cast<int>(best));
    }
    CHECK_EQ(solve(vector<int>(50, 20)), 50);
    CHECK_EQ(solve(vector<int>(49, -20)), 49);
    return test::finish("4133");
}
