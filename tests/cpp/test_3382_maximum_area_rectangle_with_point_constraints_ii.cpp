#include "test_util.h"

#include "../../C++/3382-maximum-area-rectangle-with-point-constraints-ii.cpp"

static long long solve(vector<int> xCoord, vector<int> yCoord) {
    return Solution().maxRectangleArea(xCoord, yCoord);
}

int main() {
    CHECK_EQ(solve({1, 1, 3, 3}, {1, 3, 1, 3}), 4LL);
    CHECK_EQ(solve({1, 1, 3, 3, 2}, {1, 3, 1, 3, 2}), -1LL);
    CHECK_EQ(solve({1, 1, 3, 3, 1, 3}, {1, 3, 1, 3, 2, 2}), 2LL);
    int found = 0;
    for (int round = 0; round < 4000; ++round) {
        set<pair<int, int>> p;
        for (int i = test::rand_int(1, 14); i > 0; --i) p.insert({test::rand_int(0, 4), test::rand_int(0, 4)});
        vector<int> xs, ys;
        for (const auto& [x, y] : p) xs.push_back(x), ys.push_back(y);
        long long expected = -1;
        for (int x1 = 0; x1 < 5; ++x1) {
            for (int x2 = x1 + 1; x2 < 5; ++x2) {
                for (int y1 = 0; y1 < 5; ++y1) {
                    for (int y2 = y1 + 1; y2 < 5; ++y2) {
                        int inside = 0;
                        for (const auto& [x, y] : p) inside += x1 <= x && x <= x2 && y1 <= y && y <= y2;
                        if (inside == 4 && p.count({x1, y1}) && p.count({x1, y2}) && p.count({x2, y1}) && p.count({x2, y2})) {
                            expected = max(expected, static_cast<long long>((x2 - x1) * (y2 - y1)));
                        }
                    }
                }
            }
        }
        found += expected > 0;
        CHECK_EQ(solve(xs, ys), expected);
    }
    CHECK(found > 200);
    vector<int> xs, ys;
    for (int i = 0; i < 200000; ++i) xs.push_back(i % 447), ys.push_back(i / 447);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(xs, ys), 1LL); }), 400);
    return test::finish("3382");
}
