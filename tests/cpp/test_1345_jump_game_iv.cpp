#include "test_util.h"

#include "../../C++/1345-jump-game-iv.cpp"

static int brute(const vector<int>& arr) {
    const int n = arr.size();
    vector<vector<int>> dist(n, vector<int>(n, n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) dist[i][j] = 0;
            else if (abs(i - j) == 1 || arr[i] == arr[j]) dist[i][j] = 1;
        }
    }
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
        }
    }
    return dist[0][n - 1];
}

int main() {
    const auto solve = [](vector<int> arr) { return Solution().minJumps(arr); };
    CHECK_EQ(solve({100, -23, -23, 404, 100, 23, 23, 23, 3, 404}), 3);
    CHECK_EQ(solve({7}), 0);
    CHECK_EQ(solve({7, 6, 9, 6, 9, 6, 9, 7}), 1);
    for (int round = 0; round < 1500; ++round) {
        const auto arr = test::rand_ints(test::rand_int(1, 14), -4, 4);
        CHECK_EQ(solve(arr), brute(arr));
    }
    vector<int> distinct(50000), equal(50000, 7);
    iota(distinct.begin(), distinct.end(), -100);
    equal.back() = 8;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(distinct), 49999);
        CHECK_EQ(solve(equal), 2);
    }), 200);
    return test::finish("1345");
}
