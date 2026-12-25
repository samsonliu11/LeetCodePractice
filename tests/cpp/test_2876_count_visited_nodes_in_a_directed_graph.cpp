#include "test_util.h"

#include "../../C++/2876-count-visited-nodes-in-a-directed-graph.cpp"

static vector<int> brute(const vector<int>& edges) {
    vector<int> answer;
    for (int start = 0; start < static_cast<int>(edges.size()); ++start) {
        set<int> seen;
        for (int node = start; seen.insert(node).second; node = edges[node]) {}
        answer.push_back(static_cast<int>(seen.size()));
    }
    return answer;
}

int main() {
    const auto solve = [](vector<int> edges) { return Solution().countVisitedNodes(edges); };
    CHECK_EQ(solve({1, 2, 0, 0}), (vector<int>{3, 3, 3, 4}));
    CHECK_EQ(solve({1, 2, 3, 4, 0}), (vector<int>{5, 5, 5, 5, 5}));
    for (int round = 0; round < 5000; ++round) {
        const int n = test::rand_int(2, 10);
        vector<int> edges(n);
        for (int i = 0; i < n; ++i) {
            do edges[i] = test::rand_int(0, n - 1); while (edges[i] == i);
        }
        CHECK_EQ(solve(edges), brute(edges));
    }
    const int n = 100000;
    vector<int> tail(n);
    for (int i = 0; i < n; ++i) tail[i] = i == 0 ? 1 : i - 1;
    CHECK_FAST(test::elapsed_ms([&] {
        const auto answer = solve(tail);
        CHECK_EQ(answer[0], 2);
        CHECK_EQ(answer[n - 1], n);
    }), 100);
    return test::finish("2876");
}
