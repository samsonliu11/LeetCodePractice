#include "test_util.h"

#include "../../C++/3661-maximum-walls-destroyed-by-robots.cpp"

static int solve(vector<int> robots, vector<int> distance, vector<int> walls) {
    return Solution().maxWalls(robots, distance, walls);
}

int main() {
    CHECK_EQ(solve({4}, {3}, {1, 10}), 1);
    CHECK_EQ(solve({10, 2}, {5, 1}, {5, 2, 7}), 3);
    CHECK_EQ(solve({1, 2}, {100, 1}, {10}), 0);
    for (int round = 0; round < 1500; ++round) {
        set<int> chosen, bricks;
        const int n = test::rand_int(1, 6);
        while (static_cast<int>(chosen.size()) < n) chosen.insert(test::rand_int(1, 20));
        for (int i = test::rand_int(1, 10); i > 0; --i) bricks.insert(test::rand_int(1, 20));
        vector<int> robots(chosen.begin(), chosen.end()), walls(bricks.begin(), bricks.end());
        shuffle(robots.begin(), robots.end(), test::rng());
        shuffle(walls.begin(), walls.end(), test::rng());
        const auto distance = test::rand_ints(n, 1, 7);
        size_t best = 0;
        for (int mask = 0; mask < 1 << n; ++mask) {
            set<int> hit;
            for (int i = 0; i < n; ++i) {
                for (int step = 0, x = robots[i]; step <= distance[i]; ++step, x += mask >> i & 1 ? 1 : -1) {
                    if (step && chosen.count(x)) break;
                    if (bricks.count(x)) hit.insert(x);
                }
            }
            best = max(best, hit.size());
        }
        CHECK_EQ(solve(robots, distance, walls), static_cast<int>(best));
    }
    return test::finish("3661");
}
