#include "test_util.h"

#include "../../C++/3454-separate-squares-ii.cpp"

static double solve(vector<vector<int>> squares) {
    return Solution().separateSquares(squares);
}

int main() {
    CHECK(abs(solve({{0, 0, 1}, {2, 2, 1}}) - 1.0) < 1e-5);
    CHECK(abs(solve({{0, 0, 2}, {1, 1, 1}}) - 1.0) < 1e-5);
    for (int round = 0; round < 800; ++round) {
        vector<vector<int>> squares;
        for (int i = test::rand_int(1, 6); i > 0; --i) {
            squares.push_back({test::rand_int(0, 8), test::rand_int(0, 12), test::rand_int(1, 5)});
        }
        vector<int> rows(20);
        for (int y = 0; y < 20; ++y) {
            for (int x = 0; x < 20; ++x) {
                rows[y] += any_of(squares.begin(), squares.end(), [&](const auto& s) {
                    return s[0] <= x && x < s[0] + s[2] && s[1] <= y && y < s[1] + s[2];
                });
            }
        }
        const double half = accumulate(rows.begin(), rows.end(), 0) / 2.0;
        double below = 0, expected = 0;
        for (int y = 0; y < 20; ++y) {
            if (below + rows[y] >= half) {
                expected = y + (half - below) / rows[y];
                break;
            }
            below += rows[y];
        }
        CHECK(abs(solve(squares) - expected) < 1e-5);
    }
    vector<vector<int>> many;
    for (int i = 0; i < 50000; ++i) many.push_back({test::rand_int(0, 1000000000), test::rand_int(0, 1000000000), test::rand_int(1, 100000)});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(many) > 0); }), 600);
    return test::finish("3454");
}
