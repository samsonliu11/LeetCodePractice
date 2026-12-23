#include "test_util.h"

#include "../../C++/1494-parallel-courses-ii.cpp"

// Breadth-first search trying every legal selection of at most k courses.
static int brute(int n, const vector<vector<int>>& relations, int k) {
    const int full = (1 << n) - 1;
    vector<int> distance(full + 1, -1);
    queue<int> pending;
    pending.push(0);
    distance[0] = 0;
    while (!pending.empty()) {
        const int done = pending.front();
        pending.pop();
        for (int chosen = 1; chosen <= full; ++chosen) {
            if ((chosen & done) || __builtin_popcount(chosen) > k) continue;
            const bool legal = all_of(relations.begin(), relations.end(), [&](const vector<int>& r) {
                return !(chosen >> (r[1] - 1) & 1) || (done >> (r[0] - 1) & 1);
            });
            if (legal && distance[done | chosen] < 0) {
                distance[done | chosen] = distance[done] + 1;
                pending.push(done | chosen);
            }
        }
    }
    return distance[full];
}

int main() {
    const auto solve = [](int n, vector<vector<int>> relations, int k) {
        return Solution().minNumberOfSemesters(n, relations, k);
    };
    CHECK_EQ(solve(4, {{2, 1}, {3, 1}, {1, 4}}, 2), 3);
    CHECK_EQ(solve(5, {{2, 1}, {3, 1}, {4, 1}, {1, 5}}, 2), 4);
    CHECK_EQ(solve(11, {}, 2), 6);
    for (int round = 0; round < 400; ++round) {
        const int n = test::rand_int(1, 6);
        vector<int> label(n);
        iota(label.begin(), label.end(), 1);
        shuffle(label.begin(), label.end(), test::rng());
        vector<vector<int>> relations;
        const int percent = test::rand_int(0, 60);
        for (int a = 0; a < n; ++a)
            for (int b = a + 1; b < n; ++b)
                if (test::rand_int(1, 100) <= percent) relations.push_back({label[a], label[b]});
        const int k = test::rand_int(1, n);
        CHECK_EQ(solve(n, relations, k), brute(n, relations, k));
    }
    const double ms = test::elapsed_ms([&] {
        for (int k = 1; k <= 15; ++k) CHECK_EQ(solve(15, {}, k), (15 + k - 1) / k);
    });
    CHECK_FAST(ms, 5000);
    return test::finish("1494");
}
