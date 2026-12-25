#include "test_util.h"

#include "../../C++/2813-maximum-elegance-of-a-k-length-subsequence.cpp"

static long long solve(vector<vector<int>> items, int k) {
    return Solution().findMaximumElegance(items, k);
}

int main() {
    CHECK_EQ(solve({{3, 2}, {5, 1}, {10, 1}}, 2), 17LL);
    CHECK_EQ(solve({{3, 1}, {3, 1}, {2, 2}, {5, 3}}, 3), 19LL);
    CHECK_EQ(solve({{1, 1}, {2, 1}, {3, 1}}, 3), 7LL);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 9), k = test::rand_int(1, n);
        vector<vector<int>> items(n);
        for (auto& item : items) item = {test::rand_int(1, 15), test::rand_int(1, n)};
        long long best = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            if (__builtin_popcount(static_cast<unsigned>(mask)) != k) continue;
            long long total = 0;
            set<int> kinds;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) total += items[i][0], kinds.insert(items[i][1]);
            }
            best = max(best, total + static_cast<long long>(kinds.size() * kinds.size()));
        }
        CHECK_EQ(solve(items, k), best);
    }
    return test::finish("2813");
}
