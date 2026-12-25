#include "test_util.h"

#include "../../C++/1406-stone-game-iii.cpp"

static string solve(vector<int> stoneValue) {
    return Solution().stoneGameIII(stoneValue);
}

static pair<int, int> play(const vector<int>& v, size_t i) {
    if (i == v.size()) return {0, 0};
    pair<int, int> best{INT_MIN, 0};
    int taken = 0;
    for (size_t j = i; j < min(v.size(), i + 3); ++j) {
        taken += v[j];
        const auto rest = play(v, j + 1);
        best = max(best, {taken + rest.second, rest.first});
    }
    return best;
}

int main() {
    CHECK_EQ(solve({1, 2, 3, 7}), "Bob");
    CHECK_EQ(solve({1, 2, 3, -9}), "Alice");
    CHECK_EQ(solve({1, 2, 3, 6}), "Tie");
    for (int round = 0; round < 500; ++round) {
        const auto v = test::rand_ints(test::rand_int(1, 11), -4, 4);
        const auto [a, b] = play(v, 0);
        CHECK_EQ(solve(v), string(a > b ? "Alice" : a < b ? "Bob" : "Tie"));
    }
    return test::finish("1406");
}
