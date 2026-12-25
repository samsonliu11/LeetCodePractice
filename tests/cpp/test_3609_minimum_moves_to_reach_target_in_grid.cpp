#include "test_util.h"

#include "../../C++/3609-minimum-moves-to-reach-target-in-grid.cpp"

static int solve(int sx, int sy, int tx, int ty) {
    return Solution().minMoves(sx, sy, tx, ty);
}

int main() {
    CHECK_EQ(solve(1, 2, 5, 4), 2);
    CHECK_EQ(solve(0, 1, 2, 3), 3);
    CHECK_EQ(solve(1, 1, 2, 2), -1);
    for (int sx = 0; sx <= 6; ++sx) {
        for (int sy = 0; sy <= 6; ++sy) {
            map<pair<int, int>, int> steps{{{sx, sy}, 0}};
            vector<pair<int, int>> todo{{sx, sy}};
            for (size_t i = 0; i < todo.size(); ++i) {
                const auto [x, y] = todo[i];
                const int m = max(x, y), next = steps[{x, y}] + 1;
                for (const auto& p : {make_pair(x + m, y), make_pair(x, y + m)}) {
                    if (p.first <= 40 && p.second <= 40 && steps.emplace(p, next).second) todo.push_back(p);
                }
            }
            for (int tx = sx; tx <= 40; ++tx) {
                for (int ty = sy; ty <= 40; ++ty) {
                    CHECK_EQ(solve(sx, sy, tx, ty), (steps.count({tx, ty}) ? steps[{tx, ty}] : -1));
                }
            }
        }
    }
    CHECK_EQ(solve(1, 0, 536870912, 0), 29);
    return test::finish("3609");
}
