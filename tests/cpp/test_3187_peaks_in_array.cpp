#include "test_util.h"

#include "../../C++/3187-peaks-in-array.cpp"

static vector<int> solve(vector<int> nums, vector<vector<int>> queries) {
    return Solution().countOfPeaks(nums, queries);
}

int main() {
    CHECK_EQ(solve({3, 1, 4, 2, 5}, {{2, 3, 4}, {1, 0, 4}}), (vector<int>{0}));
    CHECK_EQ(solve({4, 1, 4, 2, 1, 5}, {{2, 2, 4}, {1, 0, 2}, {1, 0, 4}}), (vector<int>{0, 1}));
    for (int round = 0; round < 1000; ++round) {
        const int n = test::rand_int(3, 12);
        const auto nums = test::rand_ints(n, 1, 6);
        auto now = nums;
        vector<vector<int>> queries;
        vector<int> expected;
        for (int i = 0; i < 20; ++i) {
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            if (test::rand_int(0, 1)) {
                queries.push_back({2, a, now[a] = test::rand_int(1, 6)});
                continue;
            }
            if (a > b) swap(a, b);
            queries.push_back({1, a, b});
            int count = 0;
            for (int j = a + 1; j < b; ++j) count += now[j] > now[j - 1] && now[j] > now[j + 1];
            expected.push_back(count);
        }
        CHECK_EQ(solve(nums, queries), expected);
    }
    vector<vector<int>> queries;
    for (int i = 0; i < 100000; ++i) queries.push_back(i % 2 ? vector<int>{1, 0, 99999} : vector<int>{2, i, i + 1});
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(vector<int>(100000, 1), queries).size() == 50000); }), 100);
    return test::finish("3187");
}
