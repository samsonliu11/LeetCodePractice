#include "test_util.h"

#include "../../C++/1359-count-all-valid-pickup-and-delivery-options.cpp"

static int brute(int n) {
    // pickups remaining x deliveries pending, counted event by event with labelled orders.
    const function<int(int, int)> count = [&](int waiting, int carrying) -> int {
        if (waiting + carrying == 0) return 1;
        int total = 0;
        for (int i = 0; i < waiting; ++i) total += count(waiting - 1, carrying + 1);
        for (int i = 0; i < carrying; ++i) total += count(waiting, carrying - 1);
        return total;
    };
    return count(n, 0);
}

int main() {
    const auto solve = [](int n) { return Solution().countOrders(n); };
    CHECK_EQ(solve(1), 1);
    CHECK_EQ(solve(2), 6);
    CHECK_EQ(solve(3), 90);
    for (int n = 1; n <= 5; ++n) CHECK_EQ(solve(n), brute(n));
    // Independent two-dimensional count of (pickups made, deliveries made) for all n.
    constexpr int kMax = 500;
    constexpr long long kMod = 1000000007;
    vector<vector<long long>> ways(kMax + 1, vector<long long>(kMax + 1));
    vector<long long> factorial(kMax + 1, 1);
    for (int i = 1; i <= kMax; ++i) factorial[i] = factorial[i - 1] * i % kMod;
    ways[0][0] = 1;
    for (int p = 0; p <= kMax; ++p)
        for (int d = 0; d <= p; ++d) {
            if (p > d && p > 0) ways[p][d] = (ways[p][d] + ways[p - 1][d]) % kMod;
            if (d > 0) ways[p][d] = (ways[p][d] + ways[p][d - 1] * (p - d + 1)) % kMod;
        }
    for (int n = 1; n <= kMax; ++n) CHECK_EQ(static_cast<long long>(solve(n)), ways[n][n] * factorial[n] % kMod);
    return test::finish("1359");
}
