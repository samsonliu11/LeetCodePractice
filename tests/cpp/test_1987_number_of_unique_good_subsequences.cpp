#include "test_util.h"

#include "../../C++/1987-number-of-unique-good-subsequences.cpp"

static int solve(string binary) {
    return Solution().numberOfUniqueGoodSubsequences(binary);
}

int main() {
    CHECK_EQ(solve("001"), 2);
    CHECK_EQ(solve("11"), 2);
    CHECK_EQ(solve("101"), 5);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(1, 11);
        const string s = test::rand_string(n, "01");
        set<string> good;
        for (int mask = 1; mask < 1 << n; ++mask) {
            string part;
            for (int i = 0; i < n; ++i) {
                if (mask >> i & 1) part += s[i];
            }
            if (part == "0" || part[0] == '1') good.insert(part);
        }
        CHECK_EQ(solve(s), static_cast<int>(good.size()));
    }
    return test::finish("1987");
}
