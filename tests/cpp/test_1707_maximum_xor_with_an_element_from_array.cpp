#include "test_util.h"

#include "../../C++/1707-maximum-xor-with-an-element-from-array.cpp"

static vector<int> brute(const vector<int>& nums, const vector<vector<int>>& queries) {
    vector<int> answer;
    for (const auto& query : queries) {
        int best = -1;
        for (int num : nums) {
            if (num <= query[1]) best = max(best, num ^ query[0]);
        }
        answer.push_back(best);
    }
    return answer;
}

static vector<vector<int>> random_queries(int count, int top) {
    vector<vector<int>> queries(count);
    for (auto& query : queries) query = test::rand_ints(2, 0, top);
    return queries;
}

int main() {
    const auto solve = [](vector<int> nums, vector<vector<int>> queries) {
        return Solution().maximizeXor(nums, queries);
    };
    CHECK_EQ(solve({0, 1, 2, 3, 4}, {{3, 1}, {1, 3}, {5, 6}}), (vector<int>{3, 3, 7}));
    CHECK_EQ(solve({5, 2, 4, 6, 6, 3}, {{12, 4}, {8, 1}, {6, 3}}), (vector<int>{15, -1, 5}));
    for (int round = 0; round < 1500; ++round) {
        const int top = round % 3 ? 20 : 1000000000;
        const auto nums = test::rand_ints(test::rand_int(1, 10), 0, top);
        const auto queries = random_queries(10, top);
        CHECK_EQ(solve(nums, queries), brute(nums, queries));
    }
    const auto nums = test::rand_ints(100000, 0, 1000000000);
    const auto queries = random_queries(100000, 1000000000);
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(nums, queries).size(), size_t{100000}); }), 1000);
    return test::finish("1707");
}
