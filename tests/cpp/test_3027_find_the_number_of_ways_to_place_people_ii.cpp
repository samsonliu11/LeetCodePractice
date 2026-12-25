#include "test_util.h"

#include "../../C++/3027-find-the-number-of-ways-to-place-people-ii.cpp"

static int solve(vector<vector<int>> points) {
    return Solution().numberOfPairs(points);
}

int main() {
    CHECK_EQ(solve({{1, 1}, {2, 2}, {3, 3}}), 0);
    CHECK_EQ(solve({{6, 2}, {4, 4}, {2, 6}}), 2);
    CHECK_EQ(solve({{3, 1}, {1, 3}, {1, 1}}), 2);
    for (int round = 0; round < 1000; ++round) {
        set<vector<int>> chosen;
        for (int i = test::rand_int(2, 14); i > 0; --i) chosen.insert({test::rand_int(-3, 3), test::rand_int(-3, 3)});
        if (chosen.size() < 2) continue;
        const vector<vector<int>> p(chosen.begin(), chosen.end());
        int expected = 0;
        for (const auto& a : p) {
            for (const auto& b : p) {
                if (a == b || a[0] > b[0] || a[1] < b[1]) continue;
                expected += count_if(p.begin(), p.end(), [&](const auto& q) {
                    return a[0] <= q[0] && q[0] <= b[0] && b[1] <= q[1] && q[1] <= a[1];
                }) == 2;
            }
        }
        CHECK_EQ(solve(p), expected);
    }
    return test::finish("3027");
}
