#include "test_util.h"

#include "../../C++/2897-apply-operations-on-array-to-maximize-sum-of-squares.cpp"

static int solve(vector<int> nums, int k) {
    return Solution().maxSum(nums, k);
}

int main() {
    CHECK_EQ(solve({2, 6, 5, 8}, 2), 261);
    CHECK_EQ(solve({4, 5, 4, 7}, 3), 90);
    for (int round = 0; round < 300; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 4), 1, 15);
        const int n = static_cast<int>(nums.size()), k = test::rand_int(1, n);
        set<vector<int>> seen{nums};
        vector<vector<int>> todo{nums};
        int expected = 0;
        while (!todo.empty()) {
            const auto now = todo.back();
            todo.pop_back();
            auto sorted = now;
            sort(sorted.rbegin(), sorted.rend());
            int total = 0;
            for (int i = 0; i < k; ++i) total += sorted[i] * sorted[i];
            expected = max(expected, total);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    if (i == j) continue;
                    auto next = now;
                    next[i] = now[i] & now[j];
                    next[j] = now[i] | now[j];
                    if (seen.insert(next).second) todo.push_back(next);
                }
            }
        }
        CHECK_EQ(solve(nums, k), expected);
    }
    return test::finish("2897");
}
