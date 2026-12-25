#include "test_util.h"

#include "../../C++/2246-longest-path-with-different-adjacent-characters.cpp"

static int brute(const vector<int>& parent, const string& s) {
    const int n = static_cast<int>(parent.size());
    vector<vector<int>> dist(n, vector<int>(n, 1000));
    for (int v = 0; v < n; ++v) {
        dist[v][v] = 1;
        if (v > 0 && s[v] != s[parent[v]]) dist[v][parent[v]] = dist[parent[v]][v] = 2;
    }
    int longest = 1;
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j] - 1);
        }
    }
    for (const auto& row : dist) {
        for (int d : row) {
            if (d < 500) longest = max(longest, d);
        }
    }
    return longest;
}

static vector<int> random_parents(int n, int reach) {
    vector<int> name(n), parent(n, -1);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin() + 1, name.end(), test::rng());
    for (int i = 1; i < n; ++i) parent[name[i]] = name[test::rand_int(max(0, i - reach), i - 1)];
    return parent;
}

int main() {
    const auto solve = [](vector<int> parent, string s) {
        return Solution().longestPath(parent, s);
    };
    CHECK_EQ(solve({-1, 0, 0, 1, 1, 2}, "abacbe"), 3);
    CHECK_EQ(solve({-1, 0, 0, 0}, "aabc"), 3);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 12);
        const auto parent = random_parents(n, test::rand_int(1, 12));
        const string s = test::rand_string(n, "abc");
        CHECK_EQ(solve(parent, s), brute(parent, s));
    }
    const int n = 100000;
    string alternating(n, 'a');
    vector<int> chain(n);
    for (int i = 0; i < n; ++i) {
        chain[i] = i - 1;
        if (i % 2) alternating[i] = 'b';
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(chain, alternating), n);
        CHECK_EQ(solve(chain, string(n, 'z')), 1);
    }), 200);
    return test::finish("2246");
}
