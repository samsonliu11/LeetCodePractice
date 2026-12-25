#include "test_util.h"

#include "../../C++/1611-minimum-one-bit-operations-to-make-integers-zero.cpp"

int main() {
    const auto solve = [](int n) { return Solution().minimumOneBitOperations(n); };
    CHECK_EQ(solve(3), 2);
    CHECK_EQ(solve(6), 4);
    // Shortest paths from 0; the operations are reversible.
    const int limit = 1 << 14;
    vector<int> dist(limit, -1), order{0};
    dist[0] = 0;
    for (size_t at = 0; at < order.size(); ++at) {
        const int now = order[at];
        for (const int to : {now ^ 1, now ^ (now & -now) << 1}) {
            if (to < limit && dist[to] < 0) {
                dist[to] = dist[now] + 1;
                order.push_back(to);
            }
        }
    }
    CHECK_EQ(order.size(), static_cast<size_t>(limit));
    for (int n = 0; n < limit; ++n) CHECK_EQ(solve(n), dist[n]);
    CHECK_EQ(solve(1 << 29), (1 << 30) - 1);
    return test::finish("1611");
}
