#include "test_util.h"

#include "../../C++/2050-parallel-courses-iii.cpp"

// Month-by-month simulation that starts every course as early as possible.
static int brute(int n, const vector<vector<int>>& relations, const vector<int>& time) {
    vector<int> left = time;
    for (int month = 0;; ++month) {
        if (all_of(left.begin(), left.end(), [](int t) { return t == 0; })) return month;
        vector<int> runnable;
        for (int i = 0; i < n; ++i) {
            bool ok = left[i] > 0;
            for (const auto& r : relations) ok = ok && (r[1] != i + 1 || left[r[0] - 1] == 0);
            if (ok) runnable.push_back(i);
        }
        for (int i : runnable) --left[i];
    }
}

int main() {
    const auto solve = [](int n, vector<vector<int>> relations, vector<int> time) {
        return Solution().minimumTime(n, relations, time);
    };
    CHECK_EQ(solve(3, {{1, 3}, {2, 3}}, {3, 2, 5}), 8);
    CHECK_EQ(solve(5, {{1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}}, {1, 2, 3, 4, 5}), 12);
    CHECK_EQ(solve(1, {}, {7}), 7);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 7), percent = test::rand_int(0, 100);
        vector<int> order(n);
        iota(order.begin(), order.end(), 1);
        shuffle(order.begin(), order.end(), test::rng());
        vector<vector<int>> relations;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (test::rand_int(1, 100) <= percent) relations.push_back({order[i], order[j]});
        const auto time = test::rand_ints(n, 1, 9);
        CHECK_EQ(solve(n, relations, time), brute(n, relations, time));
    }
    constexpr int kSize = 50000;
    vector<vector<int>> chain;
    for (int i = kSize; i > 1; --i) chain.push_back({i, i - 1});
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(kSize, chain, vector<int>(kSize, 10000)), 500000000);
    }), 200);
    return test::finish("2050");
}
