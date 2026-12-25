#include "test_util.h"

#include "../../C++/1681-minimum-incompatibility.cpp"

static int brute(const vector<int>& nums, vector<set<int>>& groups, size_t size, size_t i) {
    if (i == nums.size()) {
        int total = 0;
        for (const auto& group : groups) total += *group.rbegin() - *group.begin();
        return total;
    }
    int best = INT_MAX;
    for (auto& group : groups) {
        if (group.size() == size || !group.insert(nums[i]).second) continue;
        best = min(best, brute(nums, groups, size, i + 1));
        group.erase(nums[i]);
    }
    return best;
}

int main() {
    const auto solve = [](vector<int> nums, int k) {
        return Solution().minimumIncompatibility(nums, k);
    };
    CHECK_EQ(solve({1, 2, 1, 4}, 2), 4);
    CHECK_EQ(solve({6, 3, 8, 1, 3, 1, 2, 2}, 4), 6);
    CHECK_EQ(solve({5, 3, 3, 6, 3, 3}, 3), -1);
    for (int round = 0; round < 500; ++round) {
        const int k = test::rand_int(1, 4), size = test::rand_int(1, 8 / k);
        const auto nums = test::rand_ints(k * size, 1, k * size);
        vector<set<int>> groups(k);
        const int expected = brute(nums, groups, size, 0);
        CHECK_EQ(solve(nums, k), expected == INT_MAX ? -1 : expected);
    }
    vector<int> all(16);
    iota(all.begin(), all.end(), 1);
    CHECK_FAST(test::elapsed_ms([&] {
        for (int k : {1, 2, 4, 8, 16}) CHECK_EQ(solve(all, k), 16 - k);
    }), 1000);
    return test::finish("1681");
}
