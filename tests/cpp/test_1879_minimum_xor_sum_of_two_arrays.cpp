#include "test_util.h"

#include "../../C++/1879-minimum-xor-sum-of-two-arrays.cpp"

static int brute(const vector<int>& a, vector<int> b) {
    sort(b.begin(), b.end());
    int best = INT_MAX;
    do {
        int sum = 0;
        for (size_t i = 0; i < a.size(); ++i) sum += a[i] ^ b[i];
        best = min(best, sum);
    } while (next_permutation(b.begin(), b.end()));
    return best;
}

// Subset DP: a distinct exact method that reaches the full input size.
static int subsets(const vector<int>& a, const vector<int>& b) {
    const int n = a.size();
    vector<int> best(1 << n, INT_MAX);
    best[0] = 0;
    for (int used = 1; used < 1 << n; ++used) {
        const int row = bitset<32>(used).count() - 1;
        for (int j = 0; j < n; ++j)
            if (used >> j & 1) best[used] = min(best[used], best[used ^ 1 << j] + (a[row] ^ b[j]));
    }
    return best.back();
}

int main() {
    const auto solve = [](vector<int> a, vector<int> b) { return Solution().minimumXORSum(a, b); };
    CHECK_EQ(solve({1, 2}, {2, 3}), 2);
    CHECK_EQ(solve({1, 0, 3}, {5, 3, 4}), 8);
    CHECK_EQ(solve({0}, {10000000}), 10000000);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 6), limit = round % 2 ? 10000000 : 7;
        const auto a = test::rand_ints(n, 0, limit), b = test::rand_ints(n, 0, limit);
        CHECK_EQ(solve(a, b), brute(a, b));
    }
    for (int round = 0; round < 20; ++round) {
        const auto a = test::rand_ints(14, 0, 10000000), b = test::rand_ints(14, 0, 10000000);
        CHECK_EQ(solve(a, b), subsets(a, b));
    }
    CHECK_EQ(solve(vector<int>(14, 0), vector<int>(14, 10000000)), 140000000);
    return test::finish("1879");
}
