#include "test_util.h"

#include "../../C++/0335-self-crossing.cpp"

// Walks unit by unit and reports any lattice point visited twice.
static bool brute(const vector<int>& distance) {
    constexpr int kMoves[4][2] = {{0, 1}, {-1, 0}, {0, -1}, {1, 0}};
    set<pair<int, int>> visited{{0, 0}};
    int x = 0, y = 0;
    for (size_t i = 0; i < distance.size(); ++i)
        for (int step = 0; step < distance[i]; ++step) {
            x += kMoves[i % 4][0];
            y += kMoves[i % 4][1];
            if (!visited.emplace(x, y).second) return true;
        }
    return false;
}

int main() {
    const auto solve = [](vector<int> distance) { return Solution().isSelfCrossing(distance); };
    CHECK_EQ(solve({2, 1, 1, 2}), true);
    CHECK_EQ(solve({1, 2, 3, 4}), false);
    CHECK_EQ(solve({1, 1, 1, 2, 1}), true);
    CHECK_EQ(solve({1}), false);
    // Every sequence of up to seven moves with lengths 1..5.
    for (int length = 1; length <= 7; ++length) {
        int total = 1;
        for (int i = 0; i < length; ++i) total *= length == 7 ? 4 : 5;
        const int base = length == 7 ? 4 : 5;
        for (int code = 0; code < total; ++code) {
            vector<int> distance(length);
            for (int i = 0, rest = code; i < length; ++i, rest /= base) distance[i] = rest % base + 1;
            CHECK_EQ(solve(distance), brute(distance));
        }
    }
    for (int round = 0; round < 3000; ++round) {
        // Mostly spiralling walks, which cross late if at all.
        vector<int> distance(test::rand_int(1, 14));
        const int turn = test::rand_int(0, distance.size());
        for (int i = 0; i < static_cast<int>(distance.size()); ++i)
            distance[i] = max(1, (i < turn ? i : 2 * turn - i) + test::rand_int(0, 2));
        CHECK_EQ(solve(distance), brute(distance));
    }
    vector<int> spiral(100000);
    iota(spiral.begin(), spiral.end(), 1);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(spiral), false); }), 10);
    return test::finish("0335");
}
