#include "test_util.h"

#include "../../C++/1340-jump-game-v.cpp"

static int brute(const vector<int>& arr, int d, int from) {
    int best = 0;
    for (int to = 0; to < static_cast<int>(arr.size()); ++to) {
        if (to == from || abs(to - from) > d) continue;
        const auto [low, high] = minmax(from, to);
        bool clear = true;
        for (int k = low; k <= high; ++k) clear = clear && (k == from || arr[k] < arr[from]);
        if (clear) best = max(best, brute(arr, d, to));
    }
    return best + 1;
}

int main() {
    const auto solve = [](vector<int> arr, int d) { return Solution().maxJumps(arr, d); };
    CHECK_EQ(solve({6, 4, 14, 6, 8, 13, 9, 7, 10, 6, 12}, 2), 4);
    CHECK_EQ(solve({3, 3, 3, 3, 3}, 3), 1);
    CHECK_EQ(solve({7, 6, 5, 4, 3, 2, 1}, 1), 7);
    for (int round = 0; round < 1500; ++round) {
        const auto arr = test::rand_ints(test::rand_int(1, 9), 1, 9);
        const int d = test::rand_int(1, static_cast<int>(arr.size()));
        int expected = 0;
        for (int i = 0; i < static_cast<int>(arr.size()); ++i) expected = max(expected, brute(arr, d, i));
        CHECK_EQ(solve(arr, d), expected);
    }
    vector<int> stairs(1000);
    iota(stairs.begin(), stairs.end(), 1);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(stairs, 1000), 1000); }), 50);
    return test::finish("1340");
}
