#include "test_util.h"

#include "../../C++/1028-recover-a-tree-from-preorder-traversal.cpp"

static string encode(const TreeNode* node, int depth) {
    if (!node) return "";
    return string(depth, '-') + to_string(node->val) + encode(node->left, depth + 1) + encode(node->right, depth + 1);
}

static bool same(const TreeNode* a, const TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

// An only child must be a left child in this format.
static void normalize(TreeNode* node) {
    if (!node) return;
    if (!node->left) swap(node->left, node->right);
    normalize(node->left);
    normalize(node->right);
}

int main() {
    const auto check = [](const string& traversal, TreeNode* expected) {
        TreeNode* actual = Solution().recoverFromPreorder(traversal);
        CHECK(same(actual, expected));
        test::free_tree(actual);
        test::free_tree(expected);
    };
    check("1-2--3--4-5--6--7", test::make_tree({1, 2, 5, 3, 4, 6, 7}));
    check("1-2--3---4-5--6---7", test::make_tree({1, 2, 5, 3, nullopt, 6, nullopt, 4, nullopt, 7}));
    check("1-401--349---90--88", test::make_tree({1, 401, nullopt, 349, 88, 90}));
    check("1000000000", test::make_tree({1000000000}));
    for (int round = 0; round < 2000; ++round) {
        TreeNode* root = test::rand_tree(test::rand_int(1, 25), 1, round % 2 ? 9 : 1000000000);
        normalize(root);
        check(encode(root, 0), root);
    }
    TreeNode* chain = nullptr;
    for (int i = 0; i < 1000; ++i) chain = new TreeNode(1000000000, chain, nullptr);
    check(encode(chain, 0), chain);
    return test::finish("1028");
}
