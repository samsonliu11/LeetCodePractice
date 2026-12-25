#include "test_util.h"

#include "../../C++/4041-minimum-operations-to-form-subset-sum-ii.cpp"

static int solve(vector<int> nums, int sum) {
    return Solution().minOperations(nums, sum);
}

int main() {
    CHECK_EQ(solve({10, 2}, 13), 3);
    CHECK_EQ(solve({6, 3}, 8), 2);
    CHECK_EQ(solve({2, 2}, 7), -1);
    int possible = 0;
    for (int round = 0; round < 500; ++round) {
        const auto nums = test::rand_ints(test::rand_int(1, 4), 1, 20);
        const int sum = test::rand_int(1, 60);
        map<int, int> totals{{0, 0}};
        for (int x : nums) {
            map<int, int> steps{{x, 0}};
            queue<int> open({x});
            while (!open.empty()) {
                const int v = open.front();
                open.pop();
                for (int w : {2 * v, v / 2}) {
                    if (w <= 300 && steps.emplace(w, steps[v] + 1).second) open.push(w);
                }
            }
            auto next = totals;
            for (const auto& [t, c] : totals) {
                for (const auto& [v, d] : steps) {
                    const auto [it, fresh] = next.emplace(t + v, c + d);
                    if (!fresh) it->second = min(it->second, c + d);
                }
            }
            totals.swap(next);
        }
        possible += totals.count(sum) > 0;
        CHECK_EQ(solve(nums, sum), totals.count(sum) ? totals[sum] : -1);
    }
    CHECK(possible > 200);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(test::rand_ints(100, 1, 500), 5000) >= 0); }), 150);
    return test::finish("4041");
}
