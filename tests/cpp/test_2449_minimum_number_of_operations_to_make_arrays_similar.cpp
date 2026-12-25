#include "test_util.h"

#include "../../C++/2449-minimum-number-of-operations-to-make-arrays-similar.cpp"

static long long solve(vector<int> nums, vector<int> target) {
    return Solution().makeSimilar(nums, target);
}

int main() {
    CHECK_EQ(solve({8, 12, 6}, {2, 14, 10}), 2LL);
    CHECK_EQ(solve({1, 2, 5}, {4, 1, 3}), 1LL);
    CHECK_EQ(solve({1, 1, 1, 1, 1}, {1, 1, 1, 1, 1}), 0LL);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 6);
        const auto nums = test::rand_ints(n, 5, 14);
        auto target = nums;
        for (int step = test::rand_int(0, 8); step > 0 && n > 1; --step) {
            const int i = test::rand_int(0, n - 1), j = (i + test::rand_int(1, n - 1)) % n;
            if (target[j] > 2) target[i] += 2, target[j] -= 2;
        }
        shuffle(target.begin(), target.end(), test::rng());
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        long long expected = LLONG_MAX;
        do {
            long long raised = 0;
            bool good = true;
            for (int i = 0; i < n; ++i) {
                good = good && (nums[i] - target[p[i]]) % 2 == 0;
                raised += max(target[p[i]] - nums[i], 0);
            }
            if (good) expected = min(expected, raised / 2);
        } while (next_permutation(p.begin(), p.end()));
        CHECK_EQ(solve(nums, target), expected);
    }
    return test::finish("2449");
}
