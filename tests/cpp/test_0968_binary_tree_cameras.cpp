#include "test_util.h"

#include "../../C++/0968-binary-tree-cameras.cpp"

static int brute(TreeNode* root) {
    vector<TreeNode*> nodes{root};
    vector<int> parent{-1};
    for (size_t i = 0; i < nodes.size(); ++i)
        for (TreeNode* child : {nodes[i]->left, nodes[i]->right})
            if (child) {
                nodes.push_back(child);
                parent.push_back(i);
            }
    const int n = nodes.size();
    vector<int> watch(n);
    for (int i = 0; i < n; ++i) {
        watch[i] |= 1 << i;
        if (parent[i] >= 0) {
            watch[i] |= 1 << parent[i];
            watch[parent[i]] |= 1 << i;
        }
    }
    int best = n;
    for (int mask = 0; mask < 1 << n; ++mask) {
        int seen = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) seen |= watch[i];
        if (seen == (1 << n) - 1) best = min(best, static_cast<int>(bitset<32>(mask).count()));
    }
    return best;
}

int main() {
    const auto check = [](TreeNode* root, int expected) {
        CHECK_EQ(Solution().minCameraCover(root), expected);
        test::free_tree(root);
    };
    check(test::make_tree({0, 0, nullopt, 0, 0}), 1);
    check(test::make_tree({0, 0, nullopt, 0, nullopt, 0, nullopt, nullopt, 0}), 2);
    check(test::make_tree({0}), 1);
    for (int round = 0; round < 1000; ++round) {
        TreeNode* root = test::rand_tree(test::rand_int(1, 11), 0, 0);
        check(root, brute(root));
    }
    TreeNode* chain = nullptr;
    for (int i = 0; i < 1000; ++i) chain = new TreeNode(0, chain, nullptr);
    check(chain, 334);
    return test::finish("0968");
}
