#include "test_util.h"

#include "../../C++/1569-number-of-ways-to-reorder-array-to-get-same-bst.cpp"

static int solve(vector<int> nums) {
    return Solution().numOfWays(nums);
}

static vector<int> preorder(const vector<int>& nums) {
    if (nums.empty()) return {};
    vector<int> small, big, out{nums[0]};
    for (int x : nums) {
        if (x < nums[0]) small.push_back(x);
        if (x > nums[0]) big.push_back(x);
    }
    for (int x : preorder(small)) out.push_back(x);
    for (int x : preorder(big)) out.push_back(x);
    return out;
}

int main() {
    CHECK_EQ(solve({2, 1, 3}), 1);
    CHECK_EQ(solve({3, 4, 5, 1, 2}), 5);
    CHECK_EQ(solve({1, 2, 3}), 0);
    for (int n = 1; n <= 6; ++n) {
        vector<int> order(n);
        iota(order.begin(), order.end(), 1);
        map<vector<int>, int> same;
        do ++same[preorder(order)];
        while (next_permutation(order.begin(), order.end()));
        do CHECK_EQ(solve(order), same[preorder(order)] - 1);
        while (next_permutation(order.begin(), order.end()));
    }
    vector<int> line(1000);
    iota(line.begin(), line.end(), 1);
    CHECK_EQ(solve(line), 0);
    return test::finish("1569");
}
