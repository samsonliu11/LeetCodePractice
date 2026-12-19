#include "test_util.h"
#include "../../C++/1494-parallel-courses-ii.cpp"

// BFS over taken-course sets, allowing any nonempty batch of at most k available courses.
static int brute(int n, const vector<vector<int>>& rel, int k) {
    vector<int> pre(n, 0);
    for (const auto& r : rel) pre[r[1] - 1] |= 1 << (r[0] - 1);
    const int full = (1 << n) - 1;
    vector<int> dist(1 << n, -1);
    dist[0] = 0;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        const int mask = q.front();
        q.pop();
        if (mask == full) return dist[mask];
        int avail = 0;
        for (int c = 0; c < n; ++c) {
            if (!(mask >> c & 1) && (pre[c] & mask) == pre[c]) avail |= 1 << c;
        }
        for (int sub = avail; sub; sub = (sub - 1) & avail) {
            if (__builtin_popcount(sub) <= k && dist[mask | sub] == -1) {
                dist[mask | sub] = dist[mask] + 1;
                q.push(mask | sub);
            }
        }
    }
    return -1;
}

static vector<vector<int>> random_dag(int n, int percent) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 1);
    shuffle(order.begin(), order.end(), test::rng());
    vector<vector<int>> rel;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (test::rand_int(0, 99) < percent) rel.push_back({order[i], order[j]});
        }
    }
    return rel;
}

static int run(int n, vector<vector<int>> rel, int k) { return Solution().minNumberOfSemesters(n, rel, k); }

int main() {
    CHECK_EQ(run(4, {{2, 1}, {3, 1}, {1, 4}}, 2), 3);
    CHECK_EQ(run(5, {{2, 1}, {3, 1}, {4, 1}, {1, 5}}, 2), 4);

    CHECK_EQ(run(1, {}, 1), 1);
    CHECK_EQ(run(15, {}, 15), 1);
    CHECK_EQ(run(15, {}, 4), 4);
    CHECK_EQ(run(3, {{1, 2}, {2, 3}}, 3), 3);
    // Greedy by available count fails here: course 1 heads a long chain and must go first.
    CHECK_EQ(run(6, {{1, 2}, {2, 3}, {3, 4}}, 2), 4);
    CHECK_EQ(run(12, {{1, 2}, {2, 3}, {4, 5}, {5, 6}, {7, 8}, {8, 9}, {10, 11}, {11, 12}}, 3), 4);

    for (int iter = 0; iter < 1500; ++iter) {
        const int n = test::rand_int(1, 9);
        const auto rel = random_dag(n, test::rand_int(0, 50));
        const int k = test::rand_int(1, n);
        CHECK_EQ(run(n, rel, k), brute(n, rel, k));
    }

    vector<vector<vector<int>>> cases = {{}, random_dag(15, 8), random_dag(15, 15)};
    vector<int> got;
    const double ms = test::elapsed_ms([&] {
        for (const auto& rel : cases) {
            for (int k : {3, 5, 7}) got.push_back(run(15, rel, k));
        }
    });
    CHECK_EQ(got[0], 5);
    CHECK_EQ(got[2], 3);
    CHECK_FAST(ms, 3000.0);

    return test::finish("1494");
}
