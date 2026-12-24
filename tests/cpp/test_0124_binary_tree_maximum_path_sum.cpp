#include "test_util.h"

#include "../../C++/0124-binary-tree-maximum-path-sum.cpp"

// Sums the unique path between every pair of nodes through their ancestor chains.
static int brute(TreeNode* root) {
    vector<vector<TreeNode*>> chains;
    const function<void(TreeNode*, vector<TreeNode*>)> visit = [&](TreeNode* node, vector<TreeNode*> chain) {
        if (!node) return;
        chain.push_back(node);
        chains.push_back(chain);
        visit(node->left, chain);
        visit(node->right, chain);
    };
    visit(root, {});
    int best = INT_MIN;
    for (const auto& a : chains)
        for (const auto& b : chains) {
            size_t common = 0;
            while (common < a.size() && common < b.size() && a[common] == b[common]) ++common;
            int sum = a[common - 1]->val;
            for (size_t i = common; i < a.size(); ++i) sum += a[i]->val;
            for (size_t i = common; i < b.size(); ++i) sum += b[i]->val;
            best = max(best, sum);
        }
    return best;
}

int main() {
    const auto check = [](TreeNode* root, int expected) {
        CHECK_EQ(Solution().maxPathSum(root), expected);
        test::free_tree(root);
    };
    check(test::make_tree({1, 2, 3}), 6);
    check(test::make_tree({-10, 9, 20, nullopt, nullopt, 15, 7}), 42);
    check(test::make_tree({-3}), -3);
    check(test::make_tree({-2, -1, -3}), -1);
    for (int round = 0; round < 1500; ++round) {
        TreeNode* root = test::rand_tree(test::rand_int(1, 12), round % 2 ? -10 : -1000, round % 2 ? 10 : 200);
        check(root, brute(root));
    }
    TreeNode* deep = new TreeNode(1000);
    for (int i = 1; i < 30000; ++i) deep = i % 2 ? new TreeNode(1000, deep, nullptr) : new TreeNode(1000, nullptr, deep);
    CHECK_FAST(test::elapsed_ms([&] { check(deep, 30000000); }), 50);
    return test::finish("0124");
}
