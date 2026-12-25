#include "test_util.h"

#include "../../C++/2791-count-paths-that-can-form-a-palindrome-in-a-tree.cpp"

static long long solve(vector<int> parent, string s) {
    return Solution().countPalindromePaths(parent, s);
}

int main() {
    CHECK_EQ(solve({-1, 0, 0, 1, 1, 2}, "acaabc"), 8LL);
    CHECK_EQ(solve({-1, 0, 0, 0, 0}, "aaaaa"), 10LL);
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 12);
        vector<int> name(n), parent(n, -1);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin() + 1, name.end(), test::rng());
        for (int v = 1; v < n; ++v) parent[name[v]] = name[test::rand_int(0, v - 1)];
        const string s = test::rand_string(n, "abcd");
        long long expected = 0;
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                map<char, int> count;
                for (int end : {u, v}) {
                    for (int x = end; x; x = parent[x]) ++count[s[x]];
                }
                int odd = 0;
                for (const auto& [letter, times] : count) odd += times % 2;
                expected += odd <= 1;
            }
        }
        CHECK_EQ(solve(parent, s), expected);
    }
    vector<int> chain(100000);
    iota(chain.begin(), chain.end(), -1);
    CHECK_EQ(solve(chain, string(100000, 'a')), 4999950000LL);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(chain, test::rand_string(100000, "abcdefghijklmnopqrstuvwxyz")) > 0);
    }), 600);
    return test::finish("2791");
}
