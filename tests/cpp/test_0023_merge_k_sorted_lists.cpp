#include "test_util.h"
#include "../../C++/0023-merge-k-sorted-lists.cpp"

static void check_merge(const vector<vector<int>>& input) {
    vector<ListNode*> lists;
    vector<int> expected;
    for (const auto& values : input) {
        lists.push_back(test::make_list(values));
        expected.insert(expected.end(), values.begin(), values.end());
    }
    sort(expected.begin(), expected.end());
    ListNode* merged = Solution().mergeKLists(lists);
    CHECK_EQ(test::list_values(merged), expected);
    test::free_list(merged);
}

int main() {
    check_merge({{1, 4, 5}, {1, 3, 4}, {2, 6}});
    check_merge({});
    check_merge({{}});

    check_merge({{}, {}, {}});
    check_merge({{}, {1}, {}});
    check_merge({{-10000, 0, 10000}});
    check_merge({{5, 5, 5}, {5}, {5, 5}});
    check_merge({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    check_merge({{7, 8, 9}, {4, 5, 6}, {1, 2, 3}});

    for (int iter = 0; iter < 2000; ++iter) {
        vector<vector<int>> input(test::rand_int(0, 12));
        for (auto& values : input) {
            values.resize(test::rand_int(0, 10));
            for (int& value : values) value = test::rand_int(-20, 20);
            sort(values.begin(), values.end());
        }
        check_merge(input);
    }

    vector<vector<int>> singles(10000);
    for (auto& values : singles) values = {test::rand_int(-10000, 10000)};
    check_merge(singles);

    vector<vector<int>> wide(20, vector<int>(500));
    for (auto& values : wide) {
        for (int& value : values) value = test::rand_int(-10000, 10000);
        sort(values.begin(), values.end());
    }
    check_merge(wide);

    return test::finish("0023");
}
