#include "test_util.h"

#include "../../C++/2809-minimum-time-to-make-array-sum-at-most-x.cpp"

static int brute(const vector<int>& nums1, const vector<int>& nums2, int x) {
    set<vector<int>> states{nums1};
    for (int seconds = 0; seconds <= static_cast<int>(nums1.size()) + 1; ++seconds) {
        set<vector<int>> next;
        for (auto state : states) {
            if (accumulate(state.begin(), state.end(), 0) <= x) return seconds;
            for (size_t i = 0; i < state.size(); ++i) state[i] += nums2[i];
            next.insert(state);
            for (int& value : state) {
                const int kept = exchange(value, 0);
                next.insert(state);
                value = kept;
            }
        }
        states.swap(next);
    }
    return -1;
}

int main() {
    const auto solve = [](vector<int> nums1, vector<int> nums2, int x) {
        return Solution().minimumTime(nums1, nums2, x);
    };
    CHECK_EQ(solve({1, 2, 3}, {1, 2, 3}, 4), 3);
    CHECK_EQ(solve({1, 2, 3}, {3, 3, 3}, 4), -1);
    for (int round = 0; round < 600; ++round) {
        const int n = test::rand_int(1, 4);
        const auto nums1 = test::rand_ints(n, 1, 9), nums2 = test::rand_ints(n, 0, 6);
        const int x = test::rand_int(0, 30);
        CHECK_EQ(solve(nums1, nums2, x), brute(nums1, nums2, x));
    }
    const vector<int> large(1000, 1000);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(large, large, 0), -1);
        CHECK_EQ(solve(large, large, 1000000), 0);
    }), 100);
    return test::finish("2809");
}
