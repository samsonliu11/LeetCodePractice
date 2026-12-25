#include "test_util.h"

#include "../../C++/3841-palindromic-path-queries-in-a-tree.cpp"

static vector<bool> solve(int n, vector<vector<int>> edges, string s, vector<string> queries) {
    return Solution().palindromePath(n, edges, s, queries);
}

int main() {
    CHECK_EQ(solve(3, {{0, 1}, {1, 2}}, "aac", {"query 0 2", "update 1 b", "query 0 2"}), (vector<bool>{true, false}));
    CHECK_EQ(solve(4, {{0, 1}, {0, 2}, {0, 3}}, "abca", {"query 1 2", "update 0 b", "query 2 3", "update 3 a", "query 1 3"}), (vector<bool>{false, false, true}));
    for (int round = 0; round < 800; ++round) {
        const int n = test::rand_int(1, 12);
        string s = test::rand_string(n, "abc");
        const string original = s;
        vector<vector<int>> edges;
        vector<int> parent(n, -1);
        for (int v = 1; v < n; ++v) edges.push_back({v, parent[v] = test::rand_int(max(0, v - 3), v - 1)});
        vector<string> queries;
        vector<bool> expected;
        for (int i = 0; i < 20; ++i) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            if (test::rand_int(0, 2) == 0) {
                s[u] = static_cast<char>('a' + test::rand_int(0, 2));
                queries.push_back("update " + to_string(u) + " " + s[u]);
                continue;
            }
            queries.push_back("query " + to_string(u) + " " + to_string(v));
            // Parents have smaller labels, so the larger end always climbs.
            int mask = 0;
            for (; u != v; u = parent[u]) {
                if (u < v) swap(u, v);
                mask ^= 1 << (s[u] - 'a');
            }
            mask ^= 1 << (s[u] - 'a');
            expected.push_back(bitset<26>(mask).count() <= 1);
        }
        CHECK_EQ(solve(n, edges, original, queries), expected);
    }
    vector<vector<int>> path;
    vector<string> queries;
    for (int v = 1; v < 50000; ++v) path.push_back({v - 1, v});
    for (int i = 0; i < 50000; ++i) queries.push_back(i % 2 ? "query 0 49999" : "update " + to_string(i) + " b");
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK(solve(50000, path, string(50000, 'a'), queries).size() == 25000);
    }), 400);
    return test::finish("3841");
}
