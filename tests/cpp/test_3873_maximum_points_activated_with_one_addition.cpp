#include "test_util.h"

#include "../../C++/3873-maximum-points-activated-with-one-addition.cpp"

static int solve(vector<vector<int>> points) {
    return Solution().maxActivated(points);
}

int main() {
    CHECK_EQ(solve({{1, 1}, {1, 2}, {2, 2}}), 4);
    CHECK_EQ(solve({{2, 2}, {1, 1}, {3, 3}}), 3);
    CHECK_EQ(solve({{2, 3}, {2, 2}, {1, 1}, {4, 5}}), 4);
    for (int round = 0; round < 500; ++round) {
        set<vector<int>> chosen;
        for (int i = test::rand_int(1, 9); i > 0; --i) chosen.insert({test::rand_int(0, 6), test::rand_int(0, 6)});
        const vector<vector<int>> p(chosen.begin(), chosen.end());
        int expected = 0;
        for (int x = 0; x <= 7; ++x) {
            for (int y = 0; y <= 7; ++y) {
                if (chosen.count({x, y})) continue;
                set<vector<int>> active{{x, y}};
                for (size_t before = 0; before != active.size();) {
                    before = active.size();
                    for (const auto& q : p) {
                        if (any_of(active.begin(), active.end(), [&](const auto& a) { return a[0] == q[0] || a[1] == q[1]; })) active.insert(q);
                    }
                }
                expected = max(expected, static_cast<int>(active.size()));
            }
        }
        CHECK_EQ(solve(p), expected);
    }
    return test::finish("3873");
}
