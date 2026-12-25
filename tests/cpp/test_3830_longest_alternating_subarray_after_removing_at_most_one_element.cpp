#include "test_util.h"

#include "../../C++/3830-longest-alternating-subarray-after-removing-at-most-one-element.cpp"

static int solve(vector<int> nums) {
    return Solution().longestAlternating(nums);
}

static int longest(const vector<int>& v) {
    int best = 0;
    for (size_t l = 0; l < v.size(); ++l) {
        for (size_t r = l; r < v.size(); ++r) {
            bool good = r == l || v[r] != v[r - 1];
            if (r > l + 1) good = good && (v[r] > v[r - 1]) != (v[r - 1] > v[r - 2]);
            if (!good) break;
            best = max(best, static_cast<int>(r - l + 1));
        }
    }
    return best;
}

int main() {
    CHECK_EQ(solve({2, 1, 3, 2}), 4);
    CHECK_EQ(solve({3, 2, 1, 2, 3, 2, 1}), 4);
    CHECK_EQ(solve({100000, 100000}), 1);
    for (int round = 0; round < 3000; ++round) {
        const auto nums = test::rand_ints(test::rand_int(2, 10), 1, 4);
        int expected = longest(nums);
        for (size_t i = 0; i < nums.size(); ++i) {
            auto rest = nums;
            rest.erase(rest.begin() + static_cast<long>(i));
            expected = max(expected, longest(rest));
        }
        CHECK_EQ(solve(nums), expected);
    }
    return test::finish("3830");
}
