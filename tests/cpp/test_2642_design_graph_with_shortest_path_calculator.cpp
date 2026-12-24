#include "test_util.h"

#include "../../C++/2642-design-graph-with-shortest-path-calculator.cpp"

static int brute(int n, const vector<vector<int>>& edges, int from, int to) {
    constexpr long long kFar = 1LL << 50;
    vector<long long> distance(n, kFar);
    distance[from] = 0;
    for (int pass = 0; pass < n; ++pass)
        for (const auto& e : edges) distance[e[1]] = min(distance[e[1]], distance[e[0]] + e[2]);
    return distance[to] >= kFar ? -1 : static_cast<int>(distance[to]);
}

int main() {
    vector<vector<int>> initial{{0, 2, 5}, {0, 1, 2}, {1, 2, 1}, {3, 0, 3}};
    Graph example(4, initial);
    CHECK_EQ(example.shortestPath(3, 2), 6);
    CHECK_EQ(example.shortestPath(0, 3), -1);
    example.addEdge({1, 3, 4});
    CHECK_EQ(example.shortestPath(0, 3), 6);
    CHECK_EQ(example.shortestPath(2, 2), 0);

    for (int round = 0; round < 300; ++round) {
        const int n = test::rand_int(1, 8);
        vector<vector<int>> all;
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (u != v) all.push_back({u, v, test::rand_int(1, round % 2 ? 1000000 : 6)});
        shuffle(all.begin(), all.end(), test::rng());
        const int start = test::rand_int(0, all.size());
        vector<vector<int>> edges(all.begin(), all.begin() + start);
        Graph graph(n, edges);
        for (int next = start;; ++next) {
            const int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            CHECK_EQ(graph.shortestPath(a, b), brute(n, edges, a, b));
            if (next == static_cast<int>(all.size())) break;
            graph.addEdge(all[next]);
            edges.push_back(all[next]);
        }
    }
    vector<vector<int>> chain;
    for (int i = 0; i < 99; ++i) chain.push_back({i, i + 1, 1000000});
    Graph large(100, chain);
    CHECK_FAST(test::elapsed_ms([&] {
        for (int i = 0; i < 100; ++i) CHECK_EQ(large.shortestPath(0, 99), 99000000);
    }), 100);
    return test::finish("2642");
}
