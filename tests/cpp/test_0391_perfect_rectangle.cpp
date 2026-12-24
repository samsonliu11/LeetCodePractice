#include "test_util.h"

#include "../../C++/0391-perfect-rectangle.cpp"

static bool brute(const vector<vector<int>>& rectangles) {
    map<pair<int, int>, int> covered;
    int left = INT_MAX, bottom = INT_MAX, right = INT_MIN, top = INT_MIN;
    for (const auto& r : rectangles) {
        left = min(left, r[0]);
        bottom = min(bottom, r[1]);
        right = max(right, r[2]);
        top = max(top, r[3]);
        for (int x = r[0]; x < r[2]; ++x)
            for (int y = r[1]; y < r[3]; ++y)
                if (++covered[{x, y}] > 1) return false;
    }
    return static_cast<int>(covered.size()) == (right - left) * (top - bottom);
}

// Recursively cuts a rectangle into an exact partition.
static void cut(int x1, int y1, int x2, int y2, int depth, vector<vector<int>>& out) {
    if (depth > 0 && x2 - x1 > 1 && test::rand_int(0, 1)) {
        const int x = test::rand_int(x1 + 1, x2 - 1);
        cut(x1, y1, x, y2, depth - 1, out);
        cut(x, y1, x2, y2, depth - 1, out);
    } else if (depth > 0 && y2 - y1 > 1) {
        const int y = test::rand_int(y1 + 1, y2 - 1);
        cut(x1, y1, x2, y, depth - 1, out);
        cut(x1, y, x2, y2, depth - 1, out);
    } else {
        out.push_back({x1, y1, x2, y2});
    }
}

int main() {
    const auto solve = [](vector<vector<int>> rectangles) { return Solution().isRectangleCover(rectangles); };
    CHECK_EQ(solve({{1, 1, 3, 3}, {3, 1, 4, 2}, {3, 2, 4, 4}, {1, 3, 2, 4}, {2, 3, 3, 4}}), true);
    CHECK_EQ(solve({{1, 1, 2, 3}, {1, 3, 2, 4}, {3, 1, 4, 2}, {3, 2, 4, 4}}), false);
    CHECK_EQ(solve({{1, 1, 3, 3}, {3, 1, 4, 2}, {1, 3, 2, 4}, {2, 2, 4, 4}}), false);
    CHECK_EQ(solve({{-100000, -100000, 100000, 100000}}), true);
    CHECK_EQ(solve({{0, 0, 1, 1}, {0, 0, 1, 1}, {0, 0, 1, 1}}), false);
    for (int round = 0; round < 3000; ++round) {
        vector<vector<int>> rectangles;
        cut(-3, -2, test::rand_int(-2, 4), test::rand_int(-1, 4), 4, rectangles);
        shuffle(rectangles.begin(), rectangles.end(), test::rng());
        CHECK_EQ(solve(rectangles), true);
        // Nudge, drop or duplicate pieces and compare against explicit unit cells.
        const int pick = test::rand_int(0, rectangles.size() - 1), kind = test::rand_int(0, 2);
        if (kind == 0) ++rectangles[pick][2 + test::rand_int(0, 1)];
        if (kind == 1) rectangles.push_back(rectangles[pick]);
        if (kind == 2 && rectangles.size() > 1) rectangles.erase(rectangles.begin() + pick);
        CHECK_EQ(solve(rectangles), brute(rectangles));
    }
    vector<vector<int>> strips;
    for (int i = 0; i < 20000; ++i) strips.push_back({-100000, i, 100000, i + 1});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(strips), true); }), 100);
    return test::finish("0391");
}
