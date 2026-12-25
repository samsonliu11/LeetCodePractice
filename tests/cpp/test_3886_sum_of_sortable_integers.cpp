#include "test_util.h"

#include "../../C++/3886-sum-of-sortable-integers.cpp"

static int solve(vector<int> nums) {
    return Solution().sortableIntegers(nums);
}

int main() {
    CHECK_EQ(solve({3, 1, 2}), 3);
    CHECK_EQ(solve({7, 6, 5}), 0);
    CHECK_EQ(solve({5, 8}), 3);
    int positive = 0;
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 12);
        auto nums = test::rand_ints(n, 1, 8);
        if (round % 2) {
            sort(nums.begin(), nums.end());
            const int k = test::rand_int(1, n);
            for (int i = 0; i + k <= n; i += k) rotate(nums.begin() + i, nums.begin() + i + test::rand_int(0, k - 1), nums.begin() + i + k);
        }
        auto sorted = nums;
        sort(sorted.begin(), sorted.end());
        int expected = 0;
        for (int k = 1; k <= n; ++k) {
            if (n % k) continue;
            bool good = true;
            for (int i = 0; i < n; i += k) {
                bool found = false;
                vector<int> block(nums.begin() + i, nums.begin() + i + k);
                for (int turn = 0; turn < k; ++turn) {
                    rotate(block.begin(), block.begin() + 1, block.end());
                    found = found || equal(block.begin(), block.end(), sorted.begin() + i);
                }
                good = good && found;
            }
            if (good) expected += k;
        }
        positive += expected > 0;
        CHECK_EQ(solve(nums), expected);
    }
    CHECK(positive > 500);
    return test::finish("3886");
}
