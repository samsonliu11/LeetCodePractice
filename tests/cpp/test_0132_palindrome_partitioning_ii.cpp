#include "test_util.h"

#include "../../C++/0132-palindrome-partitioning-ii.cpp"

static int brute(const string& s) {
    int best = INT_MAX;
    for (int mask = 0; mask < 1 << (s.size() - 1); ++mask) {
        bool ok = true;
        for (size_t begin = 0, end = 1; end <= s.size(); ++end) {
            if (end < s.size() && !(mask >> (end - 1) & 1)) continue;
            for (size_t l = begin, r = end - 1; l < r; ++l, --r) ok = ok && s[l] == s[r];
            begin = end;
        }
        if (ok) best = min(best, static_cast<int>(bitset<32>(mask).count()));
    }
    return best;
}

int main() {
    const auto solve = [](const string& s) { return Solution().minCut(s); };
    CHECK_EQ(solve("aab"), 1);
    CHECK_EQ(solve("a"), 0);
    CHECK_EQ(solve("ab"), 1);
    for (int round = 0; round < 1000; ++round) {
        const auto s = test::rand_string(test::rand_int(1, 11), round % 2 ? "ab" : "abc");
        CHECK_EQ(solve(s), brute(s));
    }
    string cycle;
    while (cycle.size() < 1998) cycle += "abc";
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(string(2000, 'a')), 0);
        CHECK_EQ(solve(cycle), 1997);
    }), 50);
    return test::finish("0132");
}
