#include "test_util.h"

#include "../../C++/1354-construct-target-array-with-multiple-sums.cpp"

static set<vector<int>> reachable(int n, int limit) {
    set<vector<int>> seen{vector<int>(n, 1)};
    vector<vector<int>> stack(seen.begin(), seen.end());
    while (!stack.empty()) {
        const auto now = stack.back();
        stack.pop_back();
        const int sum = accumulate(now.begin(), now.end(), 0);
        for (int i = 0; i < n && sum <= limit; ++i) {
            auto after = now;
            after[i] = sum;
            if (seen.insert(after).second) stack.push_back(after);
        }
    }
    return seen;
}

int main() {
    const auto solve = [](vector<int> target) { return Solution().isPossible(target); };
    CHECK_EQ(solve({9, 3, 5}), true);
    CHECK_EQ(solve({1, 1, 1, 2}), false);
    CHECK_EQ(solve({8, 5}), true);
    for (int n = 1; n <= 4; ++n) {
        const int limit = n == 4 ? 20 : 45;
        const auto possible = reachable(n, limit);
        vector<int> target(n, 1);
        while (true) {
            CHECK_EQ(solve(target), possible.count(target) > 0);
            int i = 0;
            while (i < n && target[i] == limit) target[i++] = 1;
            if (i == n) break;
            ++target[i];
        }
    }
    vector<int> wide(50000, 1);
    wide[123] = 999950001;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve({1, 1000000000}));
        CHECK(!solve({2, 1000000000}));
        CHECK_EQ(solve(wide), (999950001 - 1) % 49999 == 0);
        CHECK(!solve(vector<int>(50000, 1000000000)));
    }), 100);
    return test::finish("1354");
}
