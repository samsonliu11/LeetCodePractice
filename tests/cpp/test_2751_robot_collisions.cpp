#include "test_util.h"

#include "../../C++/2751-robot-collisions.cpp"

static vector<int> solve(vector<int> positions, vector<int> healths, string directions) {
    return Solution().survivedRobotsHealths(positions, healths, directions);
}

int main() {
    CHECK_EQ(solve({5, 4, 3, 2, 1}, {2, 17, 9, 15, 10}, "RRRRR"), (vector<int>{2, 17, 9, 15, 10}));
    CHECK_EQ(solve({3, 5, 2, 6}, {10, 10, 15, 12}, "RLRL"), (vector<int>{14}));
    CHECK_EQ(solve({1, 2, 5, 6}, {10, 10, 11, 11}, "RLRL"), (vector<int>{}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 9);
        vector<int> positions(20);
        iota(positions.begin(), positions.end(), 1);
        shuffle(positions.begin(), positions.end(), test::rng());
        positions.resize(n);
        const auto healths = test::rand_ints(n, 1, 6);
        const string directions = test::rand_string(n, "LR");
        // Survivors by position; always resolve the pair that meets first.
        map<int, int> alive;
        auto left = healths;
        for (int i = 0; i < n; ++i) alive[positions[i]] = i;
        while (true) {
            int gap = INT_MAX, at = -1;
            for (auto it = alive.begin(); it != alive.end() && next(it) != alive.end(); ++it) {
                const auto after = next(it);
                if (directions[it->second] == 'R' && directions[after->second] == 'L' && after->first - it->first < gap) {
                    gap = after->first - it->first;
                    at = it->first;
                }
            }
            if (at < 0) break;
            const auto one = alive.find(at), two = next(one);
            const int a = one->second, b = two->second;
            if (left[a] == left[b]) {
                alive.erase(two);
                alive.erase(one);
            } else if (left[a] > left[b]) {
                --left[a];
                alive.erase(two);
            } else {
                --left[b];
                alive.erase(one);
            }
        }
        vector<int> expected;
        for (int i = 0; i < n; ++i) {
            if (alive.count(positions[i])) expected.push_back(left[i]);
        }
        CHECK_EQ(solve(positions, healths, directions), expected);
    }
    return test::finish("2751");
}
