#include "test_util.h"

#include "../../C++/1001-grid-illumination.cpp"

static vector<int> brute(const vector<vector<int>>& lamps, const vector<vector<int>>& queries) {
    set<vector<int>> lit(lamps.begin(), lamps.end());
    vector<int> answer;
    for (const auto& q : queries) {
        int seen = 0;
        for (auto it = lit.begin(); it != lit.end();) {
            const int dr = abs((*it)[0] - q[0]), dc = abs((*it)[1] - q[1]);
            if (dr == 0 || dc == 0 || dr == dc) seen = 1;
            it = max(dr, dc) <= 1 ? lit.erase(it) : next(it);
        }
        answer.push_back(seen);
    }
    return answer;
}

static vector<vector<int>> cells(int count, int from, int to) {
    vector<vector<int>> result(count);
    for (auto& cell : result) cell = test::rand_ints(2, from, to);
    return result;
}

int main() {
    const auto solve = [](int n, vector<vector<int>> lamps, vector<vector<int>> queries) {
        return Solution().gridIllumination(n, lamps, queries);
    };
    CHECK_EQ(solve(5, {{0, 0}, {4, 4}}, {{1, 1}, {1, 0}}), (vector<int>{1, 0}));
    CHECK_EQ(solve(5, {{0, 0}, {4, 4}}, {{1, 1}, {1, 1}}), (vector<int>{1, 1}));
    CHECK_EQ(solve(5, {{0, 0}, {0, 4}}, {{0, 4}, {0, 1}, {1, 4}}), (vector<int>{1, 1, 0}));
    for (int round = 0; round < 3000; ++round) {
        const int n = test::rand_int(1, 9);
        const auto lamps = cells(test::rand_int(0, 6), 0, n - 1);
        const auto queries = cells(test::rand_int(0, 8), 0, n - 1);
        CHECK_EQ(solve(n, lamps, queries), brute(lamps, queries));
    }
    const int n = 1000000000;
    CHECK_EQ(solve(n, {{n - 1, n - 1}}, {{0, 0}, {n - 1, n - 2}, {0, 0}}), (vector<int>{1, 1, 0}));
    const auto lamps = cells(20000, n - 300, n - 1), queries = cells(20000, n - 300, n - 1);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(n, lamps, queries).size(), size_t{20000}); }), 500);
    return test::finish("1001");
}
