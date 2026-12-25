#include "test_util.h"

#include "../../C++/1223-dice-roll-simulation.cpp"

static int solve(int n, vector<int> rollMax) {
    return Solution().dieSimulator(n, rollMax);
}

static int brute(int n, const vector<int>& limits, int last, int run) {
    if (!n) return 1;
    int total = 0;
    for (int f = 0; f < 6; ++f) {
        const int now = f == last ? run + 1 : 1;
        if (now <= limits[f]) total += brute(n - 1, limits, f, now);
    }
    return total;
}

int main() {
    CHECK_EQ(solve(2, {1, 1, 2, 2, 2, 3}), 34);
    CHECK_EQ(solve(2, {1, 1, 1, 1, 1, 1}), 30);
    CHECK_EQ(solve(3, {1, 1, 1, 2, 2, 3}), 181);
    for (int round = 0; round < 60; ++round) {
        const int n = test::rand_int(1, 6);
        const auto limits = test::rand_ints(6, 1, 4);
        CHECK_EQ(solve(n, limits), brute(n, limits, -1, 0));
    }
    CHECK(solve(5000, {15, 15, 15, 15, 15, 15}) > 0);
    return test::finish("1223");
}
