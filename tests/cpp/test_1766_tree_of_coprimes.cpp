#include "test_util.h"

#include "../../C++/1766-tree-of-coprimes.cpp"

static pair<vector<int>, vector<vector<int>>> random_tree(int n, int reach) {
    vector<int> parent(n, -1);
    vector<vector<int>> edges;
    for (int v = 1; v < n; ++v) {
        parent[v] = test::rand_int(max(0, v - reach), v - 1);
        edges.push_back(test::rand_int(0, 1) ? vector<int>{v, parent[v]} : vector<int>{parent[v], v});
    }
    shuffle(edges.begin(), edges.end(), test::rng());
    return {parent, edges};
}

static vector<int> brute(const vector<int>& nums, const vector<int>& parent) {
    vector<int> answer;
    for (size_t v = 0; v < nums.size(); ++v) {
        int up = parent[v];
        while (up >= 0 && gcd(nums[v], nums[up]) != 1) up = parent[up];
        answer.push_back(up);
    }
    return answer;
}

int main() {
    const auto solve = [](vector<int> nums, vector<vector<int>> edges) {
        return Solution().getCoprimes(nums, edges);
    };
    CHECK_EQ(solve({2, 3, 3, 2}, {{0, 1}, {1, 2}, {1, 3}}), (vector<int>{-1, 0, 0, 1}));
    CHECK_EQ(solve({5, 6, 10, 2, 3, 6, 15}, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}}),
             (vector<int>{-1, 0, -1, 0, 0, 0, -1}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(1, 15);
        const auto [parent, edges] = random_tree(n, test::rand_int(1, 15));
        const auto nums = test::rand_ints(n, 1, round % 2 ? 12 : 50);
        CHECK_EQ(solve(nums, edges), brute(nums, parent));
    }
    const auto edges = random_tree(100000, 1).second;
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(vector<int>(100000, 6), edges), vector<int>(100000, -1));
    }), 500);
    return test::finish("1766");
}
