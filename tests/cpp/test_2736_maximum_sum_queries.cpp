#include "test_util.h"

#include "../../C++/2736-maximum-sum-queries.cpp"

static vector<int> brute(const vector<int>& a, const vector<int>& b, const vector<vector<int>>& queries) {
    vector<int> answer;
    for (const auto& q : queries) {
        int best = -1;
        for (size_t i = 0; i < a.size(); ++i)
            if (a[i] >= q[0] && b[i] >= q[1]) best = max(best, a[i] + b[i]);
        answer.push_back(best);
    }
    return answer;
}

int main() {
    const auto solve = [](vector<int> a, vector<int> b, vector<vector<int>> queries) {
        return Solution().maximumSumQueries(a, b, queries);
    };
    CHECK_EQ(solve({4, 3, 1, 2}, {2, 4, 9, 5}, {{4, 1}, {1, 3}, {2, 5}}), (vector<int>{6, 10, 7}));
    CHECK_EQ(solve({3, 2, 5}, {2, 3, 4}, {{4, 4}, {3, 2}, {1, 1}}), (vector<int>{9, 9, 9}));
    CHECK_EQ(solve({2, 1}, {2, 3}, {{3, 3}}), (vector<int>{-1}));
    CHECK_EQ(solve({1000000000}, {1000000000}, {{1000000000, 1000000000}}), (vector<int>{2000000000}));
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 15), limit = test::rand_int(1, 12);
        const auto a = test::rand_ints(n, 1, limit), b = test::rand_ints(n, 1, limit);
        const auto queries = test::rand_grid(test::rand_int(1, 15), 2, 1, limit + 1);
        CHECK_EQ(solve(a, b, queries), brute(a, b, queries));
    }
    const auto a = test::rand_ints(100000, 1, 1000000000), b = test::rand_ints(100000, 1, 1000000000);
    const auto queries = test::rand_grid(100000, 2, 1, 1000000000);
    CHECK_FAST(test::elapsed_ms([&] { solve(a, b, queries); }), 400);
    return test::finish("2736");
}
