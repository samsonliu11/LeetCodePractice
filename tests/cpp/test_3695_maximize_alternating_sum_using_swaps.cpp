#include "test_util.h"

#include "../../C++/3695-maximize-alternating-sum-using-swaps.cpp"

static long long solve(vector<int> nums, vector<vector<int>> swaps) {
    return Solution().maxAlternatingSum(nums, swaps);
}

int main() {
    CHECK_EQ(solve({1, 2, 3}, {{0, 2}, {1, 2}}), 4LL);
    CHECK_EQ(solve({1, 2, 3}, {{1, 2}}), 2LL);
    CHECK_EQ(solve({1, 1000000000, 1, 1000000000, 1, 1000000000}, {}), -2999999997LL);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(2, 6);
        const auto nums = test::rand_ints(n, 1, 20);
        set<vector<int>> chosen;
        for (int i = test::rand_int(0, 5); i > 0; --i) {
            const int a = test::rand_int(0, n - 2);
            chosen.insert({a, test::rand_int(a + 1, n - 1)});
        }
        const vector<vector<int>> swaps(chosen.begin(), chosen.end());
        set<vector<int>> seen{nums};
        vector<vector<int>> todo{nums};
        long long expected = LLONG_MIN;
        while (!todo.empty()) {
            const auto now = todo.back();
            todo.pop_back();
            long long sum = 0;
            for (int i = 0; i < n; ++i) sum += i % 2 ? -now[i] : now[i];
            expected = max(expected, sum);
            for (const auto& s : swaps) {
                auto next = now;
                swap(next[s[0]], next[s[1]]);
                if (seen.insert(next).second) todo.push_back(next);
            }
        }
        CHECK_EQ(solve(nums, swaps), expected);
    }
    return test::finish("3695");
}
