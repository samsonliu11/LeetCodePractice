#include "test_util.h"

#include "../../C++/1074-number-of-submatrices-that-sum-to-target.cpp"

static int brute(const vector<vector<int>>& m, int target) {
    const int rows = m.size(), cols = m[0].size();
    int count = 0;
    for (int top = 0; top < rows; ++top)
        for (int left = 0; left < cols; ++left)
            for (int bottom = top; bottom < rows; ++bottom)
                for (int right = left; right < cols; ++right) {
                    int sum = 0;
                    for (int r = top; r <= bottom; ++r) sum = accumulate(m[r].begin() + left, m[r].begin() + right + 1, sum);
                    count += sum == target;
                }
    return count;
}

int main() {
    const auto solve = [](vector<vector<int>> matrix, int target) {
        return Solution().numSubmatrixSumTarget(matrix, target);
    };
    CHECK_EQ(solve({{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 0), 4);
    CHECK_EQ(solve({{1, -1}, {-1, 1}}, 0), 5);
    CHECK_EQ(solve({{904}}, 0), 0);
    for (int round = 0; round < 2000; ++round) {
        const auto matrix = test::rand_grid(test::rand_int(1, 5), test::rand_int(1, 5), -3, 3);
        const int target = test::rand_int(-6, 6);
        CHECK_EQ(solve(matrix, target), brute(matrix, target));
    }
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<vector<int>>(100, vector<int>(100)), 0), 25502500);
        CHECK_EQ(solve(vector<vector<int>>(100, vector<int>(100, 1000)), 10000000), 1);
    }), 500);
    return test::finish("1074");
}
