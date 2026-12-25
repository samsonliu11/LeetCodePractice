#include "test_util.h"

#include "../../C++/1515-best-position-for-a-service-centre.cpp"

// Refines a grid of candidate centers around the best one found so far.
static double brute(const vector<vector<int>>& positions) {
    double x = 50, y = 50, best = 1e18;
    for (double step = 10; step > 1e-9; step /= 2) {
        const double cx = x, cy = y;
        for (int i = -8; i <= 8; ++i) {
            for (int j = -8; j <= 8; ++j) {
                double sum = 0;
                for (const auto& p : positions) sum += hypot(cx + i * step - p[0], cy + j * step - p[1]);
                if (sum < best) {
                    best = sum;
                    x = cx + i * step;
                    y = cy + j * step;
                }
            }
        }
    }
    return best;
}

int main() {
    const auto solve = [](vector<vector<int>> positions) {
        return Solution().getMinDistSum(positions);
    };
    CHECK(abs(solve({{0, 1}, {1, 0}, {1, 2}, {2, 1}}) - 4.0) < 1e-5);
    CHECK(abs(solve({{1, 1}, {3, 3}}) - 2.82843) < 1e-5);
    for (int round = 0; round < 60; ++round) {
        vector<vector<int>> positions(test::rand_int(1, round % 3 ? 5 : 50));
        const int side = round % 2 ? 100 : 3;
        for (auto& p : positions) p = {test::rand_int(0, side), round % 5 ? test::rand_int(0, side) : 7};
        CHECK(abs(solve(positions) - brute(positions)) < 1e-6);
    }
    vector<vector<int>> corners;
    for (int i = 0; i < 48; ++i) corners.push_back({i % 2 * 100, i / 2 % 2 * 100});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(abs(solve(corners) - 48 * sqrt(5000)) < 1e-6); }), 200);
    return test::finish("1515");
}
