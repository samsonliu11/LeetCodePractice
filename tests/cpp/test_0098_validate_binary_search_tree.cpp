#include "test_util.h"
#include "../../C++/0098-validate-binary-search-tree.cpp"

// Reference: recursive bounds check with 64-bit limits.
static bool brute(const TreeNode* node, long long low, long long high) {
    if (!node) return true;
    if (node->val <= low || node->val >= high) return false;
    return brute(node->left, low, node->val) && brute(node->right, node->val, high);
}

static bool brute(const TreeNode* root) {
    return brute(root, LLONG_MIN, LLONG_MAX);
}

static TreeNode* random_shape(int n) {
    if (n == 0) return nullptr;
    const int left = test::rand_int(0, n - 1);
    TreeNode* node = new TreeNode(0);
    node->left = random_shape(left);
    node->right = random_shape(n - 1 - left);
    return node;
}

static void assign_inorder(TreeNode* node, const vector<int>& values, size_t& index) {
    if (!node) return;
    assign_inorder(node->left, values, index);
    node->val = values[index++];
    assign_inorder(node->right, values, index);
}

static void check_level(const vector<optional<int>>& level, bool expected) {
    TreeNode* root = test::make_tree(level);
    CHECK_EQ(Solution().isValidBST(root), expected);
    CHECK_EQ(brute(root), expected);
    test::free_tree(root);
}

int main() {
    check_level({2, 1, 3}, true);
    check_level({5, 1, 4, nullopt, nullopt, 3, 6}, false);

    check_level({INT_MAX}, true);
    check_level({INT_MIN}, true);
    check_level({INT_MIN, nullopt, INT_MAX}, true);
    check_level({INT_MAX, INT_MIN}, true);
    check_level({1, 1}, false);
    check_level({1, nullopt, 1}, false);
    check_level({5, 4, 6, nullopt, nullopt, 3, 7}, false);
    check_level({3, 1, 5, 0, 2, 4, 6}, true);
    check_level({3, 1, 5, 0, 4, 2, 6}, false);

    const int extremes[] = {INT_MIN, INT_MIN + 1, -1, 0, 1, INT_MAX - 1, INT_MAX};
    for (int iter = 0; iter < 4000; ++iter) {
        const int n = test::rand_int(1, 25);
        TreeNode* root = random_shape(n);
        vector<int> values(n);
        for (int& v : values) {
            v = test::rand_int(0, 4) ? test::rand_int(-6, 6) : extremes[test::rand_int(0, 6)];
        }
        if (iter % 2 == 0) sort(values.begin(), values.end());
        size_t index = 0;
        assign_inorder(root, values, index);
        CHECK_EQ(Solution().isValidBST(root), brute(root));
        test::free_tree(root);
    }

    TreeNode* chain = nullptr;
    for (int v = 0; v < 10000; ++v) chain = new TreeNode(v, chain, nullptr);
    CHECK_EQ(Solution().isValidBST(chain), true);
    chain->left->val = chain->val;
    CHECK_EQ(Solution().isValidBST(chain), false);
    test::free_tree(chain);

    return test::finish("0098");
}
