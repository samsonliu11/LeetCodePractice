#include "test_util.h"

#include "../../C++/1857-largest-color-value-in-a-directed-graph.cpp"

// Walks every path; a path longer than n nodes proves a cycle.
static bool walk(const string& colors, const vector<vector<int>>& graph, int node, map<char, int> seen,
                 size_t length, int& best) {
    if (length > colors.size()) return false;
    best = max(best, ++seen[colors[node]]);
    for (int next : graph[node]) {
        if (!walk(colors, graph, next, seen, length + 1, best)) return false;
    }
    return true;
}

static int brute(const string& colors, const vector<vector<int>>& edges) {
    vector<vector<int>> graph(colors.size());
    for (const auto& edge : edges) graph[edge[0]].push_back(edge[1]);
    int best = 0;
    for (size_t node = 0; node < colors.size(); ++node) {
        if (!walk(colors, graph, static_cast<int>(node), {}, 1, best)) return -1;
    }
    return best;
}

int main() {
    const auto solve = [](string colors, vector<vector<int>> edges) {
        return Solution().largestPathValue(colors, edges);
    };
    CHECK_EQ(solve("abaca", {{0, 1}, {0, 2}, {2, 3}, {3, 4}}), 3);
    CHECK_EQ(solve("a", {{0, 0}}), -1);
    CHECK_EQ(solve("z", {}), 1);
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 7);
        string colors;
        for (int i = 0; i < n; ++i) colors += static_cast<char>('a' + test::rand_int(0, 2));
        vector<int> label(n);
        iota(label.begin(), label.end(), 0);
        shuffle(label.begin(), label.end(), test::rng());
        vector<vector<int>> edges;
        for (int count = test::rand_int(0, 9); count > 0; --count) {
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            // Most rounds stay acyclic by following a random order.
            if (round % 4) {
                if (a == b) continue;
                if (a > b) swap(a, b);
            }
            edges.push_back({label[a], label[b]});
        }
        CHECK_EQ(solve(colors, edges), brute(colors, edges));
    }
    vector<vector<int>> path;
    for (int v = 1; v < 100000; ++v) path.push_back({v - 1, v});
    const double ms = test::elapsed_ms([&] { CHECK_EQ(solve(string(100000, 'q'), path), 100000); });
    CHECK_FAST(ms, 1000);
    path.push_back({99999, 0});
    CHECK_EQ(solve(string(100000, 'q'), path), -1);
    return test::finish("1857");
}
