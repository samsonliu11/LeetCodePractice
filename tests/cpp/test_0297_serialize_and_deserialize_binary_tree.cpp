#include "test_util.h"

#include "../../C++/0297-serialize-and-deserialize-binary-tree.cpp"

static bool same(TreeNode* a, TreeNode* b) {
    vector<pair<TreeNode*, TreeNode*>> pending{{a, b}};
    while (!pending.empty()) {
        const auto [x, y] = pending.back();
        pending.pop_back();
        if (!x && !y) continue;
        if (!x || !y || x == y || x->val != y->val) return false;
        pending.emplace_back(x->left, y->left);
        pending.emplace_back(x->right, y->right);
    }
    return true;
}

static void round_trip(TreeNode* root) {
    // Separate codecs prove that no state is shared outside the string.
    const string data = Codec().serialize(root);
    TreeNode* copy = Codec().deserialize(data);
    CHECK(same(root, copy));
    CHECK(Codec().serialize(copy) == data);
    test::free_tree(root);
    test::free_tree(copy);
}

int main() {
    round_trip(test::make_tree({1, 2, 3, nullopt, nullopt, 4, 5}));
    round_trip(nullptr);
    round_trip(test::make_tree({-1000}));
    round_trip(test::make_tree({0, nullopt, 1000, -1}));
    round_trip(test::make_tree({INT_MIN, INT_MAX}));
    for (int round = 0; round < 2000; ++round) round_trip(test::rand_tree(test::rand_int(0, 15), -1000, 1000));
    for (int side = 0; side < 3; ++side) {
        TreeNode* root = new TreeNode(0);
        TreeNode* tail = root;
        for (int i = 1; i < 10000; ++i) {
            TreeNode* node = new TreeNode(-1000);
            (side == 0 || (side == 2 && i % 2) ? tail->left : tail->right) = node;
            tail = node;
        }
        CHECK_FAST(test::elapsed_ms([&] { round_trip(root); }), 50);
    }
    round_trip(test::rand_tree(10000, -1000, 1000));
    return test::finish("0297");
}
