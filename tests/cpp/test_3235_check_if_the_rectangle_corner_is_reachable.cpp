#include "test_util.h"

#include "../../C++/3235-check-if-the-rectangle-corner-is-reachable.cpp"

static bool solve(int xCorner, int yCorner, vector<vector<int>> circles) {
    return Solution().canReachCorner(xCorner, yCorner, circles);
}

// Raster path from corner to corner on a lattice of 16 steps per unit; circles grow by slack steps.
static bool raster(int width, int height, const vector<vector<int>>& circles, int slack) {
    const int w = 16 * width, h = 16 * height;
    vector<vector<char>> open(w + 1, vector<char>(h + 1, 1));
    for (int x = 0; x <= w; ++x) {
        for (int y = 0; y <= h; ++y) {
            // The strict version keeps off the sides.
            const bool corner = (x == 0 && y == 0) || (x == w && y == h);
            if (slack > 0 && !corner && (x == 0 || y == 0 || x == w || y == h)) open[x][y] = 0;
            for (const auto& c : circles) {
                const int dx = x - 16 * c[0], dy = y - 16 * c[1], r = 16 * c[2] + slack;
                if (dx * dx + dy * dy <= r * r) open[x][y] = 0;
            }
        }
    }
    if (!open[0][0]) return false;
    vector<pair<int, int>> todo{{0, 0}};
    open[0][0] = 0;
    while (!todo.empty()) {
        const auto [x, y] = todo.back();
        todo.pop_back();
        if (x == w && y == h) return true;
        for (int a = max(0, x - 1); a <= min(w, x + 1); ++a) {
            for (int b = max(0, y - 1); b <= min(h, y + 1); ++b) {
                if (!open[a][b]) continue;
                open[a][b] = 0;
                todo.emplace_back(a, b);
            }
        }
    }
    return false;
}

int main() {
    CHECK_EQ(solve(3, 4, {{2, 1, 1}}), true);
    CHECK_EQ(solve(3, 3, {{1, 1, 2}}), false);
    CHECK_EQ(solve(3, 3, {{2, 1, 1}, {1, 2, 1}}), false);
    CHECK_EQ(solve(4, 4, {{5, 5, 1}}), true);
    int yes = 0, no = 0;
    for (int round = 0; round < 700; ++round) {
        const int width = test::rand_int(3, 6), height = test::rand_int(3, 6);
        vector<vector<int>> circles;
        for (int i = test::rand_int(1, 5); i > 0; --i) {
            circles.push_back({test::rand_int(1, 9), test::rand_int(1, 9), test::rand_int(1, 3)});
        }
        // Grown circles leave only true paths, shrunken ones keep every true path.
        if (raster(width, height, circles, 1)) {
            ++yes;
            CHECK(solve(width, height, circles));
        } else if (!raster(width, height, circles, -1)) {
            ++no;
            CHECK(!solve(width, height, circles));
        }
    }
    CHECK(yes > 80 && no > 200);
    return test::finish("3235");
}
