#include "test_util.h"

#include "../../C++/0818-race-car.cpp"

// One breadth-first search over (position, speed) settles all targets up to the limit.
static vector<int> brute(int limit) {
    vector<int> fewest(limit + 1, -1);
    int open = limit + 1;
    set<pair<int, int>> seen{{0, 1}};
    vector<pair<int, int>> layer{{0, 1}};
    for (int steps = 0; open > 0; ++steps) {
        vector<pair<int, int>> next;
        for (const auto& [at, speed] : layer) {
            if (at >= 0 && at <= limit && fewest[at] < 0) {
                fewest[at] = steps;
                --open;
            }
            for (const auto& to : {pair{at + speed, 2 * speed}, {at, speed > 0 ? -1 : 1}}) {
                if (abs(to.first) <= 4 * limit && seen.insert(to).second) next.push_back(to);
            }
        }
        layer.swap(next);
    }
    return fewest;
}

int main() {
    const auto solve = [](int target) { return Solution().racecar(target); };
    CHECK_EQ(solve(3), 2);
    CHECK_EQ(solve(6), 5);
    const auto expected = brute(600);
    for (int target = 1; target <= 600; ++target) CHECK_EQ(solve(target), expected[target]);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(10000), 45); }), 50);
    return test::finish("0818");
}
