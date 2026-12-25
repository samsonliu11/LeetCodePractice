#include "test_util.h"

#include "../../C++/2835-minimum-operations-to-form-subsequence-with-target-sum.cpp"

static int solve(vector<int> nums, int target) {
    return Solution().minOperations(nums, target);
}

int main() {
    CHECK_EQ(solve({1, 2, 8}, 7), 1);
    CHECK_EQ(solve({1, 32, 1, 2}, 12), 2);
    CHECK_EQ(solve({1, 32, 1}, 35), -1);
    for (int round = 0; round < 400; ++round) {
        vector<int> nums;
        for (int i = test::rand_int(1, 4); i > 0; --i) nums.push_back(1 << test::rand_int(0, 4));
        sort(nums.begin(), nums.end());
        const int target = test::rand_int(1, accumulate(nums.begin(), nums.end(), 0) + 1);
        map<vector<int>, int> steps{{nums, 0}};
        vector<vector<int>> todo{nums};
        int expected = -1;
        for (size_t i = 0; i < todo.size() && expected < 0; ++i) {
            const auto now = todo[i];
            set<int> sums{0};
            for (int x : now) {
                for (int s : set<int>(sums)) sums.insert(s + x);
            }
            if (sums.count(target)) expected = steps[now];
            for (size_t j = 0; j < now.size(); ++j) {
                if (now[j] == 1) continue;
                auto next = now;
                next[j] /= 2;
                next.push_back(next[j]);
                sort(next.begin(), next.end());
                if (steps.emplace(next, steps[now] + 1).second) todo.push_back(next);
            }
        }
        CHECK_EQ(solve(nums, target), expected);
    }
    CHECK_EQ(solve({1073741824, 1073741824}, 2147483647), 30);
    CHECK_EQ(solve({1073741824}, 2147483647), -1);
    CHECK_EQ(solve({1073741824}, 1), 30);
    return test::finish("2835");
}
