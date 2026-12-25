#include "test_util.h"

#include "../../C++/0753-cracking-the-safe.cpp"

// Minimum length means every combination occurs exactly once.
static bool opens(const string& keys, int n, int k) {
    set<string> seen;
    for (size_t i = 0; i + n <= keys.size(); ++i) seen.insert(keys.substr(i, n));
    const int total = static_cast<int>(lround(pow(k, n)));
    const bool legal = all_of(keys.begin(), keys.end(), [k](char c) { return c >= '0' && c < '0' + k; });
    return legal && static_cast<int>(seen.size()) == total &&
           static_cast<int>(keys.size()) == total + n - 1;
}

int main() {
    const auto solve = [](int n, int k) { return Solution().crackSafe(n, k); };
    CHECK_EQ(solve(1, 2).size(), size_t{2});
    CHECK_EQ(solve(2, 2).size(), size_t{5});
    for (int n = 1; n <= 4; ++n) {
        for (int k = 1; k <= 10 && pow(k, n) <= 4096; ++k) CHECK(opens(solve(n, k), n, k));
    }
    return test::finish("0753");
}
