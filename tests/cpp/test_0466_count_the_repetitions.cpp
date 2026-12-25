#include "test_util.h"

#include "../../C++/0466-count-the-repetitions.cpp"

static int brute(const string& s1, int n1, const string& s2, int n2) {
    size_t at = 0, found = 0;
    for (int copy = 0; copy < n1; ++copy) {
        for (char letter : s1) {
            if (letter != s2[at]) continue;
            if (++at == s2.size()) {
                at = 0;
                ++found;
            }
        }
    }
    return static_cast<int>(found) / n2;
}

int main() {
    const auto solve = [](string s1, int n1, string s2, int n2) {
        return Solution().getMaxRepetitions(s1, n1, s2, n2);
    };
    CHECK_EQ(solve("acb", 4, "ab", 2), 2);
    CHECK_EQ(solve("acb", 1, "acb", 1), 1);
    for (int round = 0; round < 3000; ++round) {
        const auto s1 = test::rand_string(test::rand_int(1, 6), "abc");
        const auto s2 = test::rand_string(test::rand_int(1, 5), "abc");
        const int n1 = test::rand_int(1, 30), n2 = test::rand_int(1, 4);
        CHECK_EQ(solve(s1, n1, s2, n2), brute(s1, n1, s2, n2));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(100, 'a'), 1000000, "a", 1), 100000000);
        CHECK_EQ(solve("a", 1000000, string(100, 'a'), 1000000), 0);
    }), 100);
    return test::finish("0466");
}
