#include "test_util.h"
#include "../../C++/0391-perfect-rectangle.cpp"

static bool brute(const vector<vector<int>>& rects) {
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (const auto& r : rects) {
        minX = min(minX, r[0]);
        minY = min(minY, r[1]);
        maxX = max(maxX, r[2]);
        maxY = max(maxY, r[3]);
    }
    map<pair<int, int>, int> cover;
    for (const auto& r : rects) {
        for (int x = r[0]; x < r[2]; ++x) {
            for (int y = r[1]; y < r[3]; ++y) ++cover[{x, y}];
        }
    }
    for (int x = minX; x < maxX; ++x) {
        for (int y = minY; y < maxY; ++y) {
            auto it = cover.find({x, y});
            if (it == cover.end() || it->second != 1) return false;
        }
    }
    return true;
}

static bool run(vector<vector<int>> rects) { return Solution().isRectangleCover(rects); }

int main() {
    CHECK_EQ(run({{1, 1, 3, 3}, {3, 1, 4, 2}, {3, 2, 4, 4}, {1, 3, 2, 4}, {2, 3, 3, 4}}), true);
    CHECK_EQ(run({{1, 1, 2, 3}, {1, 3, 2, 4}, {3, 1, 4, 2}, {3, 2, 4, 4}}), false);
    CHECK_EQ(run({{1, 1, 3, 3}, {3, 1, 4, 2}, {1, 3, 2, 4}, {2, 2, 4, 4}}), false);

    CHECK_EQ(run({{0, 0, 1, 1}}), true);
    CHECK_EQ(run({{0, 0, 1, 1}, {0, 0, 1, 1}}), false);
    // Same total area as the bounding box but with an overlap and a gap.
    CHECK_EQ(run({{0, 0, 2, 1}, {0, 1, 2, 2}, {0, 0, 1, 1}, {1, 1, 2, 2}}), false);
    CHECK_EQ(run({{0, 0, 4, 1}, {7, 0, 8, 2}, {6, 2, 8, 3}, {5, 1, 6, 3}, {4, 0, 5, 1},
                  {6, 0, 7, 2}, {4, 2, 5, 3}, {2, 1, 4, 3}, {0, 1, 2, 2}, {0, 2, 2, 3}, {4, 1, 5, 2},
                  {5, 0, 6, 1}}),
             true);
    CHECK_EQ(run({{-100000, -100000, 100000, 100000}}), true);

    for (int iter = 0; iter < 3000; ++iter) {
        vector<vector<int>> rects;
        if (iter % 2 == 0) {
            // Random grid partition so true answers are well represented.
            int w = test::rand_int(1, 5), h = test::rand_int(1, 5);
            vector<vector<int>> owner(w, vector<int>(h, -1));
            for (int x = 0; x < w; ++x) {
                for (int y = 0; y < h; ++y) {
                    if (owner[x][y] != -1) continue;
                    int x2 = x + 1, y2 = y + 1;
                    while (x2 < w && owner[x2][y] == -1 && test::rand_int(0, 1)) ++x2;
                    while (y2 < h && test::rand_int(0, 1)) {
                        bool free = true;
                        for (int a = x; a < x2; ++a) free = free && owner[a][y2] == -1;
                        if (!free) break;
                        ++y2;
                    }
                    for (int a = x; a < x2; ++a)
                        for (int b = y; b < y2; ++b) owner[a][b] = static_cast<int>(rects.size());
                    rects.push_back({x, y, x2, y2});
                }
            }
            if (test::rand_int(0, 2) == 0) rects.erase(rects.begin() + test::rand_int(0, rects.size() - 1));
            if (rects.empty() || test::rand_int(0, 3) == 0) {
                int x = test::rand_int(0, w - 1), y = test::rand_int(0, h - 1);
                rects.push_back({x, y, x + 1, y + 1});
            }
        } else {
            int k = test::rand_int(1, 6);
            for (int i = 0; i < k; ++i) {
                int x = test::rand_int(-3, 3), y = test::rand_int(-3, 3);
                rects.push_back({x, y, x + test::rand_int(1, 3), y + test::rand_int(1, 3)});
            }
        }
        CHECK_EQ(run(rects), brute(rects));
    }

    vector<vector<int>> strips;
    for (int i = 0; i < 20000; ++i) strips.push_back({-100000 + 10 * i, -100000, -100000 + 10 * (i + 1), 100000});
    bool answer = false;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 10; ++rep) answer = run(strips);
    });
    CHECK_EQ(answer, true);
    CHECK_FAST(ms, 1500.0);

    return test::finish("0391");
}
