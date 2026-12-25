#include "test_util.h"

#include "../../C++/0629-k-inverse-pairs-array.cpp"

static map<int, int> brute(int n) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    map<int, int> count;
    do {
        int pairs = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) pairs += order[i] > order[j];
        }
        ++count[pairs];
    } while (next_permutation(order.begin(), order.end()));
    return count;
}

// Inserting the largest of `size` numbers adds 0..size-1 pairs.
static int insertion(int n, int k) {
    vector<long long> ways(k + 1);
    ways[0] = 1;
    for (int size = 2; size <= n; ++size) {
        vector<long long> next(k + 1);
        long long window = 0;
        for (int j = 0; j <= k; ++j) {
            window += ways[j];
            if (j >= size) window -= ways[j - size];
            next[j] = window % 1000000007;
        }
        ways = next;
    }
    return static_cast<int>(ways[k]);
}

int main() {
    const auto solve = [](int n, int k) { return Solution().kInversePairs(n, k); };
    CHECK_EQ(solve(3, 0), 1);
    CHECK_EQ(solve(3, 1), 2);
    for (int n = 1; n <= 7; ++n) {
        auto expected = brute(n);
        for (int k = 0; k <= 25; ++k) CHECK_EQ(solve(n, k), expected[k]);
    }
    CHECK_EQ(solve(1000, 0), 1);
    CHECK_EQ(solve(1000, 1), 999);
    for (int round = 0; round < 60; ++round) {
        const int n = test::rand_int(1, 1000), k = test::rand_int(0, 1000);
        CHECK_EQ(solve(n, k), insertion(n, k));
    }
    const int largest = insertion(1000, 1000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(1000, 1000), largest); }), 100);
    return test::finish("0629");
}
