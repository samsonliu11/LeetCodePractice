#include "test_util.h"

#include "../../C++/0882-reachable-nodes-in-subdivided-graph.cpp"

static int brute(const vector<vector<int>>& edges, int moves, int n) {
    vector<vector<int>> graph(n);
    const auto link = [&](int a, int b) {
        graph[a].push_back(b);
        graph[b].push_back(a);
    };
    for (const auto& edge : edges) {
        int last = edge[0];
        for (int i = 0; i < edge[2]; ++i) {
            graph.emplace_back();
            link(last, static_cast<int>(graph.size()) - 1);
            last = static_cast<int>(graph.size()) - 1;
        }
        link(last, edge[1]);
    }
    vector<int> dist(graph.size(), -1), queue{0};
    dist[0] = 0;
    for (size_t i = 0; i < queue.size(); ++i) {
        for (int next : graph[queue[i]]) {
            if (dist[next] < 0) {
                dist[next] = dist[queue[i]] + 1;
                queue.push_back(next);
            }
        }
    }
    return static_cast<int>(count_if(queue.begin(), queue.end(), [&](int v) { return dist[v] <= moves; }));
}

int main() {
    const auto solve = [](vector<vector<int>> edges, int maxMoves, int n) {
        return Solution().reachableNodes(edges, maxMoves, n);
    };
    CHECK_EQ(solve({{0, 1, 10}, {0, 2, 1}, {1, 2, 2}}, 6, 3), 13);
    CHECK_EQ(solve({{0, 1, 4}, {1, 2, 6}, {0, 2, 8}, {1, 3, 1}}, 10, 4), 23);
    CHECK_EQ(solve({{1, 2, 4}, {1, 4, 5}, {1, 3, 1}, {2, 3, 4}, {3, 4, 5}}, 17, 5), 1);
    CHECK_EQ(solve({}, 0, 1), 1);
    CHECK_EQ(solve({{0, 1, 10000}}, 1000000000, 2), 10002);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 7);
        vector<vector<int>> edges;
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (test::rand_int(0, 1)) edges.push_back({u, v, test::rand_int(0, 6)});
            }
        }
        const int moves = test::rand_int(0, 20);
        CHECK_EQ(solve(edges, moves, n), brute(edges, moves, n));
    }
    set<pair<int, int>> pairs;
    while (pairs.size() < 10000) {
        const int u = test::rand_int(0, 2998);
        pairs.insert({u, test::rand_int(u + 1, 2999)});
    }
    vector<vector<int>> dense;
    for (const auto& [u, v] : pairs) dense.push_back({u, v, 10000});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(dense, 1000000000, 3000) > 0); }), 200);
    return test::finish("0882");
}
