#include "test_util.h"

#include "../../C++/0913-cat-and-mouse.cpp"

// Value iteration over game length: a win must be forced within 2 * n * n plies.
static int brute(const vector<vector<int>>& graph) {
    const int n = graph.size();
    vector<vector<array<int, 2>>> value(n, vector<array<int, 2>>(n, {0, 0}));
    for (int ply = 0; ply <= 2 * n * n; ++ply) {
        auto next = value;
        for (int m = 0; m < n; ++m)
            for (int c = 1; c < n; ++c)
                for (int turn = 0; turn < 2; ++turn) {
                    if (m == 0 || m == c) {
                        next[m][c][turn] = m == 0 ? 1 : 2;
                        continue;
                    }
                    const int own = turn + 1;
                    bool win = false, draw = false;
                    for (int to : graph[turn ? c : m]) {
                        if (turn && to == 0) continue;
                        const int outcome = turn ? value[m][to][0] : value[to][c][1];
                        win = win || outcome == own;
                        draw = draw || outcome == 0;
                    }
                    next[m][c][turn] = win ? own : draw ? 0 : 3 - own;
                }
        value = next;
    }
    return value[1][2][0];
}

static vector<vector<int>> random_graph(int n, int percent) {
    while (true) {
        vector<vector<int>> graph(n);
        for (int a = 0; a < n; ++a)
            for (int b = a + 1; b < n; ++b)
                if (test::rand_int(1, 100) <= percent) {
                    graph[a].push_back(b);
                    graph[b].push_back(a);
                }
        // The cat needs a neighbour other than the hole.
        bool ok = !graph[0].empty();
        for (int v = 1; v < n; ++v) ok = ok && !graph[v].empty() && graph[v] != vector<int>{0};
        if (ok) return graph;
    }
}

int main() {
    const auto solve = [](vector<vector<int>> graph) { return Solution().catMouseGame(graph); };
    CHECK_EQ(solve({{2, 5}, {3}, {0, 4, 5}, {1, 4, 5}, {2, 3}, {0, 2, 3}}), 0);
    CHECK_EQ(solve({{1, 3}, {0}, {3}, {0, 2}}), 1);
    array<int, 3> outcomes{};
    for (int round = 0; round < 600; ++round) {
        const auto graph = random_graph(test::rand_int(4, 7), test::rand_int(30, 80));
        const int expected = brute(graph);
        ++outcomes[expected];
        CHECK_EQ(solve(graph), expected);
    }
    CHECK(outcomes[0] > 0 && outcomes[1] > 0 && outcomes[2] > 0);
    const auto dense = random_graph(50, 95);
    CHECK_FAST(test::elapsed_ms([&] { solve(dense); }), 50);
    return test::finish("0913");
}
