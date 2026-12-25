#include "test_util.h"

#include "../../C++/3229-minimum-operations-to-make-array-equal-to-target.cpp"

static long long solve(vector<int> nums, vector<int> target) {
    return Solution().minimumOperations(nums, target);
}

int main() {
    CHECK_EQ(solve({3, 5, 1, 2}, {4, 6, 2, 4}), 2LL);
    CHECK_EQ(solve({1, 3, 2}, {2, 1, 4}), 5LL);
    // Distances from zero by BFS over all arrays of length 4 with entries within [-4, 4].
    map<vector<int>, int> steps{{{0, 0, 0, 0}, 0}};
    vector<vector<int>> todo{{0, 0, 0, 0}};
    for (size_t i = 0; i < todo.size(); ++i) {
        const auto now = todo[i];
        for (int l = 0; l < 4; ++l) {
            for (int r = l; r < 4; ++r) {
                for (int change : {-1, 1}) {
                    auto next = now;
                    for (int j = l; j <= r; ++j) next[j] += change;
                    if (*max_element(next.begin(), next.end()) > 4 || *min_element(next.begin(), next.end()) < -4) continue;
                    if (steps.emplace(next, steps[now] + 1).second) todo.push_back(next);
                }
            }
        }
    }
    for (const auto& [change, count] : steps) {
        vector<int> nums(4, 5), target(4);
        for (int i = 0; i < 4; ++i) target[i] = 5 + change[i];
        CHECK_EQ(solve(nums, target), static_cast<long long>(count));
    }
    return test::finish("3229");
}
