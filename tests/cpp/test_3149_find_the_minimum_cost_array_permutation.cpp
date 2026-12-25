#include "test_util.h"

#include "../../C++/3149-find-the-minimum-cost-array-permutation.cpp"

static vector<int> solve(vector<int> nums) {
    return Solution().findPermutation(nums);
}

int main() {
    CHECK_EQ(solve({1, 0, 2}), (vector<int>{0, 1, 2}));
    CHECK_EQ(solve({0, 2, 1}), (vector<int>{0, 2, 1}));
    for (int round = 0; round < 300; ++round) {
        const int n = test::rand_int(2, 7);
        vector<int> nums(n), perm(n);
        iota(nums.begin(), nums.end(), 0);
        shuffle(nums.begin(), nums.end(), test::rng());
        iota(perm.begin(), perm.end(), 0);
        pair<int, vector<int>> best{INT_MAX, {}};
        do {
            int score = 0;
            for (int i = 0; i < n; ++i) score += abs(perm[i] - nums[perm[(i + 1) % n]]);
            best = min(best, {score, perm});
        } while (next_permutation(perm.begin(), perm.end()));
        CHECK_EQ(solve(nums), best.second);
    }
    return test::finish("3149");
}
