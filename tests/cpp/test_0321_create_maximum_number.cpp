#include "test_util.h"

#include "../../C++/0321-create-maximum-number.cpp"

static vector<int> brute(const vector<int>& a, const vector<int>& b, int k) {
    // reachable[{i, j}]: best number of the current length that uses a[..i) and b[..j).
    map<pair<int, int>, vector<int>> now{{{0, 0}, {}}};
    for (int length = 0; length < k; ++length) {
        map<pair<int, int>, vector<int>> next;
        for (const auto& [at, digits] : now) {
            for (int i = at.first; i < static_cast<int>(a.size()); ++i) {
                auto longer = digits;
                longer.push_back(a[i]);
                auto& slot = next[{i + 1, at.second}];
                slot = max(slot, longer);
            }
            for (int j = at.second; j < static_cast<int>(b.size()); ++j) {
                auto longer = digits;
                longer.push_back(b[j]);
                auto& slot = next[{at.first, j + 1}];
                slot = max(slot, longer);
            }
        }
        now = next;
    }
    vector<int> best;
    for (const auto& entry : now) best = max(best, entry.second);
    return best;
}

int main() {
    const auto solve = [](vector<int> nums1, vector<int> nums2, int k) {
        return Solution().maxNumber(nums1, nums2, k);
    };
    CHECK_EQ(solve({3, 4, 6, 5}, {9, 1, 2, 5, 8, 3}, 5), (vector<int>{9, 8, 6, 5, 3}));
    CHECK_EQ(solve({6, 7}, {6, 0, 4}, 5), (vector<int>{6, 7, 6, 0, 4}));
    CHECK_EQ(solve({3, 9}, {8, 9}, 3), (vector<int>{9, 8, 9}));
    for (int round = 0; round < 1500; ++round) {
        const int top = round % 2 ? 2 : 9;
        auto a = test::rand_ints(test::rand_int(1, 6), 0, top);
        auto b = test::rand_ints(test::rand_int(1, 6), 0, top);
        a[0] = max(a[0], 1);
        b[0] = max(b[0], 1);
        const int k = test::rand_int(1, static_cast<int>(a.size() + b.size()));
        CHECK_EQ(solve(a, b, k), brute(a, b, k));
    }
    // Equal digits make every comparison run to the end.
    const vector<int> nines(500, 9);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(nines, nines, 1000), vector<int>(1000, 9));
        CHECK_EQ(solve(nines, nines, 500), vector<int>(500, 9));
    }), 1000);
    return test::finish("0321");
}
