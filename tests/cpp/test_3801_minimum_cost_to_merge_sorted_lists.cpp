#include "test_util.h"

#include "../../C++/3801-minimum-cost-to-merge-sorted-lists.cpp"

static long long solve(vector<vector<int>> lists) {
    return Solution().minMergeCost(lists);
}

static long long brute(const vector<vector<int>>& lists) {
    if (lists.size() == 1) return 0;
    long long best = LLONG_MAX;
    for (size_t i = 0; i < lists.size(); ++i) {
        for (size_t j = i + 1; j < lists.size(); ++j) {
            const auto &a = lists[i], &b = lists[j];
            vector<int> joined(a.size() + b.size());
            merge(a.begin(), a.end(), b.begin(), b.end(), joined.begin());
            vector<vector<int>> next{joined};
            for (size_t x = 0; x < lists.size(); ++x) {
                if (x != i && x != j) next.push_back(lists[x]);
            }
            const long long cost = static_cast<long long>(joined.size()) +
                                   abs(static_cast<long long>(a[(a.size() - 1) / 2]) - b[(b.size() - 1) / 2]);
            best = min(best, cost + brute(next));
        }
    }
    return best;
}

int main() {
    CHECK_EQ(solve({{1, 3, 5}, {2, 4}, {6, 7, 8}}), 18LL);
    CHECK_EQ(solve({{1, 1, 5}, {1, 4, 7, 8}}), 10LL);
    CHECK_EQ(solve({{1}, {3}}), 4LL);
    CHECK_EQ(solve({{1}, {1}}), 2LL);
    for (int round = 0; round < 400; ++round) {
        vector<vector<int>> lists(test::rand_int(2, 5));
        for (auto& list : lists) {
            list = test::rand_ints(test::rand_int(1, 4), -9, 9);
            sort(list.begin(), list.end());
        }
        CHECK_EQ(solve(lists), brute(lists));
    }
    vector<vector<int>> many(12, vector<int>(166, 1000000000));
    many[0].assign(166, -1000000000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK(solve(many) > 2000000000LL); }), 100);
    return test::finish("3801");
}
