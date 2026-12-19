#include "test_util.h"
#include "../../C++/0420-strong-password-checker.cpp"

static int kind(char c) {
    if (islower(static_cast<unsigned char>(c))) return 1;
    if (isupper(static_cast<unsigned char>(c))) return 2;
    if (isdigit(static_cast<unsigned char>(c))) return 4;
    return 0;
}

// Exact edit distance to the language of strong passwords, via DP over
// (input position, output length, last char, run length, character classes seen).
static int brute(const string& s) {
    string alphabet = "xyXY89";
    for (char c : s) {
        if (alphabet.find(c) == string::npos) alphabet += c;
    }
    const int n = s.size(), a = alphabet.size();
    const int INF = 1e9;
    // state index: ((len * (a + 1) + last) * 3 + run) * 8 + mask
    auto id = [&](int len, int last, int run, int mask) { return ((len * (a + 1) + last) * 3 + run) * 8 + mask; };
    const int states = 21 * (a + 1) * 3 * 8;
    vector<vector<int>> dp(n + 1, vector<int>(states, INF));
    dp[0][id(0, a, 0, 0)] = 0;
    int best = INF;
    for (int i = 0; i <= n; ++i) {
        for (int len = 0; len <= 20; ++len) {
            for (int last = 0; last <= a; ++last) {
                for (int run = 0; run < 3; ++run) {
                    for (int mask = 0; mask < 8; ++mask) {
                        const int cur = dp[i][id(len, last, run, mask)];
                        if (cur == INF) continue;
                        if (i == n && len >= 6 && mask == 7) best = min(best, cur);
                        if (i < n) {
                            int& del = dp[i + 1][id(len, last, run, mask)];
                            del = min(del, cur + 1);
                        }
                        if (len == 20) continue;
                        for (int c = 0; c < a; ++c) {
                            const int nrun = c == last ? run + 1 : 1;
                            if (nrun > 2) continue;
                            const int next = id(len + 1, c, nrun, mask | kind(alphabet[c]));
                            // insert keeps i; inserts only grow len so states stay acyclic.
                            if (dp[i][next] > cur + 1) dp[i][next] = cur + 1;
                            if (i < n) {
                                int& emit = dp[i + 1][next];
                                emit = min(emit, cur + (alphabet[c] == s[i] ? 0 : 1));
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

int main() {
    CHECK_EQ(Solution().strongPasswordChecker("a"), 5);
    CHECK_EQ(Solution().strongPasswordChecker("aA1"), 3);
    CHECK_EQ(Solution().strongPasswordChecker("1337C0d3"), 0);

    CHECK_EQ(Solution().strongPasswordChecker("aaa111"), 2);
    CHECK_EQ(Solution().strongPasswordChecker("aaaaaaaaaaaaaaaaaaaaa"), 7);
    CHECK_EQ(Solution().strongPasswordChecker("ABABABABABABABABABAB1"), 2);
    CHECK_EQ(Solution().strongPasswordChecker("bbaaaaaaaaaaaaaaacccccc"), 8);
    CHECK_EQ(Solution().strongPasswordChecker("FFFFFFFFFFFFFFF11111111111111111111AAA"), 23);
    CHECK_EQ(Solution().strongPasswordChecker("...."), 3);
    CHECK_EQ(Solution().strongPasswordChecker(string(50, '!')), 30 + 6);

    const string pools[] = {"aA1", "a.", "aaA", "a1!.", "aB1."};
    for (int iter = 0; iter < 400; ++iter) {
        const string& pool = pools[iter % 5];
        string s(test::rand_int(1, iter % 4 == 0 ? 30 : 24), ' ');
        int i = 0;
        while (i < static_cast<int>(s.size())) {
            const char c = pool[test::rand_int(0, pool.size() - 1)];
            int len = test::rand_int(1, 6);
            while (len-- > 0 && i < static_cast<int>(s.size())) s[i++] = c;
        }
        CHECK_EQ(Solution().strongPasswordChecker(s), brute(s));
    }

    vector<string> big;
    for (int k = 0; k < 64; ++k) {
        string s(50, ' ');
        for (char& c : s) c = "aA1."[test::rand_int(0, k % 4)];
        big.push_back(s);
    }
    long long sum = 0;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 3000; ++rep) {
            for (const auto& s : big) sum += Solution().strongPasswordChecker(s);
        }
    });
    CHECK(sum > 0);
    CHECK_FAST(ms, 2000.0);

    return test::finish("0420");
}
