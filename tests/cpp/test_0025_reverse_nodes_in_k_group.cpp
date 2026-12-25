#include "test_util.h"

#include "../../C++/0025-reverse-nodes-in-k-group.cpp"

static void check(const vector<int>& values, int k) {
    vector<int> expected = values;
    for (size_t i = 0; i + k <= values.size(); i += k) {
        reverse(expected.begin() + i, expected.begin() + i + k);
    }
    ListNode* head = test::make_list(values);
    map<const ListNode*, int> original;
    for (const ListNode* node = head; node; node = node->next) original[node] = node->val;
    ListNode* result = Solution().reverseKGroup(head, k);
    CHECK_EQ(test::list_values(result), expected);
    // The nodes themselves move; their values stay.
    for (const ListNode* node = result; node; node = node->next) {
        CHECK(original.count(node) && original[node] == node->val);
    }
    test::free_list(result);
}

int main() {
    check({1, 2, 3, 4, 5}, 2);
    check({1, 2, 3, 4, 5}, 3);
    check({1}, 1);
    for (int round = 0; round < 2000; ++round) {
        const int n = test::rand_int(1, 15);
        check(test::rand_ints(n, 0, 1000), test::rand_int(1, n));
    }
    for (int k : {1, 2, 4999, 5000}) check(test::rand_ints(5000, 0, 1000), k);
    return test::finish("0025");
}
