#include "test_util.h"

#include "../../C++/3864-minimum-cost-to-partition-a-binary-string.cpp"

static long long solve(string s, int encCost, int flatCost) {
    return Solution().minCost(s, encCost, flatCost);
}

static long long brute(const string& s, int enc, int flat) {
    const long long size = static_cast<long long>(s.size()), ones = count(s.begin(), s.end(), '1');
    long long best = ones ? size * ones * enc : flat;
    if (size % 2 == 0) best = min(best, brute(s.substr(0, size / 2), enc, flat) + brute(s.substr(size / 2), enc, flat));
    return best;
}

int main() {
    CHECK_EQ(solve("1010", 2, 1), 6LL);
    CHECK_EQ(solve("1010", 3, 10), 12LL);
    CHECK_EQ(solve("00", 1, 2), 2LL);
    for (int round = 0; round < 2000; ++round) {
        const string s = test::rand_string(test::rand_int(1, 32), round % 2 ? "01" : "0001");
        const int enc = test::rand_int(1, 5), flat = test::rand_int(1, 30);
        CHECK_EQ(solve(s, enc, flat), brute(s, enc, flat));
    }
    CHECK_EQ(solve(string(99999, '1'), 100000, 1), 999980000100000LL);
    return test::finish("3864");
}
