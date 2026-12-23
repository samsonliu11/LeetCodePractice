#include "test_util.h"

#include "../../C++/0023-merge-k-sorted-lists.cpp"

static void check(const vector<vector<int>>& input) {
    vector<ListNode*> lists;
    vector<int> expected;
    set<const ListNode*> original;
    for (const auto& values : input) {
        lists.push_back(test::make_list(values));
        for (const ListNode* node = lists.back(); node; node = node->next) original.insert(node);
        expected.insert(expected.end(), values.begin(), values.end());
    }
    sort(expected.begin(), expected.end());
    ListNode* merged = Solution().mergeKLists(lists);
    CHECK_EQ(test::list_values(merged), expected);
    // Reusing exactly the input nodes means nothing was leaked or copied.
    set<const ListNode*> reused;
    for (const ListNode* node = merged; node; node = node->next) reused.insert(node);
    CHECK(reused == original);
    test::free_list(merged);
}

int main() {
    check({{1, 4, 5}, {1, 3, 4}, {2, 6}});
    check({});
    check({{}});
    check({{}, {-10000}, {}});
    for (int round = 0; round < 1000; ++round) {
        vector<vector<int>> input(test::rand_int(0, 6));
        for (auto& values : input) {
            values.resize(test::rand_int(0, 6));
            for (int& value : values) value = test::rand_int(-5, 5);
            sort(values.begin(), values.end());
        }
        check(input);
    }
    check(vector<vector<int>>(10000, {7}));
    vector<vector<int>> wide(20, vector<int>(500));
    for (int i = 0; i < 20; ++i)
        for (int j = 0; j < 500; ++j) wide[i][j] = 20 * j + i - 5000;
    check(wide);
    return test::finish("0023");
}
