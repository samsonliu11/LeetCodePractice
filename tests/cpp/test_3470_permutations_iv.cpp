#include "test_util.h"

#include "../../C++/3470-permutations-iv.cpp"

static vector<int> solve(int n, long long k) {
    return Solution().permute(n, k);
}

int main() {
    CHECK_EQ(solve(4, 6LL), (vector<int>{3, 4, 1, 2}));
    CHECK_EQ(solve(3, 2LL), (vector<int>{3, 2, 1}));
    CHECK_EQ(solve(2, 3LL), (vector<int>{}));
    for (int n = 1; n <= 8; ++n) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        long long k = 0;
        do {
            bool good = true;
            for (int i = 1; i < n; ++i) good = good && (p[i] + p[i - 1]) % 2;
            if (good) CHECK_EQ(solve(n, ++k), p);
        } while (next_permutation(p.begin(), p.end()));
        CHECK_EQ(solve(n, k + 1), vector<int>());
    }
    for (const int n : {40, 99, 100}) {
        const auto p = solve(n, 1000000000000000LL);
        CHECK(static_cast<int>(set<int>(p.begin(), p.end()).size()) == n);
    }
    return test::finish("3470");
}
