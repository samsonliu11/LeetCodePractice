#include "test_util.h"

#include "../../C++/2360-longest-cycle-in-a-graph.cpp"

static int brute(const vector<int>& edges) {
    int longest = -1;
    for (int start = 0; start < static_cast<int>(edges.size()); ++start) {
        int node = edges[start], length = 1;
        while (node >= 0 && node != start && length <= static_cast<int>(edges.size())) {
            node = edges[node];
            ++length;
        }
        if (node == start) longest = max(longest, length);
    }
    return longest;
}

int main() {
    const auto solve = [](vector<int> edges) { return Solution().longestCycle(edges); };
    CHECK_EQ(solve({3, 3, 4, 2, 3}), 3);
    CHECK_EQ(solve({2, -1, 3, 1}), -1);
    for (int round = 0; round < 5000; ++round) {
        const int n = test::rand_int(2, 10);
        vector<int> edges(n);
        for (int i = 0; i < n; ++i) {
            do edges[i] = test::rand_int(-1, n - 1); while (edges[i] == i);
        }
        CHECK_EQ(solve(edges), brute(edges));
    }
    const int n = 100000;
    vector<int> ring(n), path(n);
    for (int i = 0; i < n; ++i) {
        ring[i] = (i + 1) % n;
        path[i] = i - 1;
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(ring), n);
        CHECK_EQ(solve(path), -1);
    }), 100);
    return test::finish("2360");
}
