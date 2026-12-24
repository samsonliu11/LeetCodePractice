#include "test_util.h"

#include "../../C++/0085-maximal-rectangle.cpp"

static int brute(const vector<vector<char>>& m) {
    const int rows = m.size(), cols = m[0].size();
    int best = 0;
    for (int top = 0; top < rows; ++top)
        for (int left = 0; left < cols; ++left)
            for (int bottom = top; bottom < rows; ++bottom)
                for (int right = left; right < cols; ++right) {
                    bool full = true;
                    for (int r = top; r <= bottom; ++r)
                        for (int c = left; c <= right; ++c) full = full && m[r][c] == '1';
                    if (full) best = max(best, (bottom - top + 1) * (right - left + 1));
                }
    return best;
}

int main() {
    const auto solve = [](vector<vector<char>> matrix) { return Solution().maximalRectangle(matrix); };
    CHECK_EQ(solve({{'1', '0', '1', '0', '0'}, {'1', '0', '1', '1', '1'}, {'1', '1', '1', '1', '1'}, {'1', '0', '0', '1', '0'}}), 6);
    CHECK_EQ(solve({{'0'}}), 0);
    CHECK_EQ(solve({{'1'}}), 1);
    for (int round = 0; round < 800; ++round) {
        vector<vector<char>> matrix(test::rand_int(1, 6), vector<char>(test::rand_int(1, 6)));
        const int density = test::rand_int(30, 95);
        for (auto& row : matrix)
            for (char& cell : row) cell = test::rand_int(0, 99) < density ? '1' : '0';
        CHECK_EQ(solve(matrix), brute(matrix));
    }
    const vector<vector<char>> full(200, vector<char>(200, '1'));
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(full), 40000); }), 20);
    return test::finish("0085");
}
