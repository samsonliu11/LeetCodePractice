#include "test_util.h"

#include "../../C++/2911-minimum-changes-to-make-k-semi-palindromes.cpp"

static int solve(string s, int k) {
    return Solution().minimumChanges(s, k);
}

static int repair(const string& s) {
    const int n = static_cast<int>(s.size());
    int best = 1000;
    for (int d = 1; d < n; ++d) {
        if (n % d) continue;
        int changes = 0;
        for (int offset = 0; offset < d; ++offset) {
            string group;
            for (int i = offset; i < n; i += d) group += s[i];
            for (size_t i = 0; i < group.size() / 2; ++i) changes += group[i] != group[group.size() - 1 - i];
        }
        best = min(best, changes);
    }
    return best;
}

static int brute(const string& s, int k) {
    if (k == 1) return repair(s);
    int best = 1000;
    for (size_t cut = 1; cut < s.size(); ++cut) best = min(best, repair(s.substr(0, cut)) + brute(s.substr(cut), k - 1));
    return best;
}

int main() {
    CHECK_EQ(solve("abcac", 2), 1);
    CHECK_EQ(solve("abcdef", 2), 2);
    CHECK_EQ(solve("aabbaa", 3), 0);
    for (int round = 0; round < 500; ++round) {
        const int n = test::rand_int(2, 12), k = test::rand_int(1, min(n / 2, 4));
        const string s = test::rand_string(n, "abc");
        CHECK_EQ(solve(s, k), brute(s, k));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(test::rand_string(200, "ab"), 100) >= 0, true);
    }), 300);
    return test::finish("2911");
}
