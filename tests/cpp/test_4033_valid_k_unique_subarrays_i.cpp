#include "test_util.h"

#include "../../C++/4033-valid-k-unique-subarrays-i.cpp"

static vector<bool> solve(vector<int> nums, int k, vector<vector<int>> queries) {
    return Solution().validSubarrays(nums, k, queries);
}

int main() {
    CHECK_EQ(solve({1, 2, 2, 1}, 2, {{0, 1}, {0, 3}, {1, 2}}), (vector<bool>{false, true, false}));
    CHECK_EQ(solve({3, 3, 3}, 1, {{1, 2}, {0, 2}}), (vector<bool>{true, false}));
    int valid = 0;
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 12), k = test::rand_int(1, min(n, 3));
        const auto nums = test::rand_ints(n, 1, test::rand_int(1, 4));
        vector<vector<int>> queries;
        vector<bool> expected;
        for (int l = 0; l < n; ++l) {
            map<int, int> count;
            ++count[nums[l]];
            for (int r = l + 1; r < n; ++r) {
                ++count[nums[r]];
                bool good = static_cast<int>(count.size()) == k;
                for (const auto& [value, times] : count) good = good && times % 2 == 0;
                queries.push_back({l, r});
                expected.push_back(good);
                valid += good;
            }
        }
        CHECK_EQ(solve(nums, k, queries), expected);
    }
    CHECK(valid > 1000);
    vector<int> mirrored(100000);
    for (int i = 0; i < 50000; ++i) mirrored[i] = mirrored[99999 - i] = i + 1;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(mirrored, 50000, vector<vector<int>>(100000, {0, 99999}))[0]);
    }), 1500);
    return test::finish("4033");
}
