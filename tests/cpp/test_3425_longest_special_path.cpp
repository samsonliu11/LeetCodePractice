#include "test_util.h"

#include "../../C++/3425-longest-special-path.cpp"

static vector<int> solve(vector<vector<int>> edges, vector<int> nums) {
    return Solution().longestSpecialPath(edges, nums);
}

int main() {
    CHECK_EQ(solve({{0, 1, 2}, {1, 2, 3}, {1, 3, 5}, {1, 4, 4}, {2, 5, 6}}, {2, 1, 2, 1, 3, 1}), (vector<int>{6, 2}));
    CHECK_EQ(solve({{1, 0, 8}}, {2, 2}), (vector<int>{0, 1}));
    for (int round = 0; round < 1500; ++round) {
        const int n = test::rand_int(2, 12);
        const auto nums = test::rand_ints(n, 0, 6);
        vector<vector<int>> edges;
        vector<int> parent(n), up(n);
        for (int v = 1; v < n; ++v) {
            parent[v] = test::rand_int(max(0, v - 2), v - 1);
            up[v] = test::rand_int(1, 4);
            edges.push_back({v, parent[v], up[v]});
        }
        vector<int> expected{0, 1};
        for (int v = 0; v < n; ++v) {
            set<int> seen{nums[v]};
            for (int x = v, length = 0; x && seen.insert(nums[parent[x]]).second; x = parent[x]) {
                length += up[x];
                const int count = static_cast<int>(seen.size());
                if (length > expected[0]) expected = {length, count};
                else if (length == expected[0]) expected[1] = min(expected[1], count);
            }
        }
        shuffle(edges.begin(), edges.end(), test::rng());
        CHECK_EQ(solve(edges, nums), expected);
    }
    vector<vector<int>> path;
    vector<int> nums(50000);
    iota(nums.begin(), nums.end(), 0);
    for (int v = 1; v < 50000; ++v) path.push_back({v - 1, v, 1000});
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(path, nums), (vector<int>{49999000, 50000})); }), 100);
    return test::finish("3425");
}
