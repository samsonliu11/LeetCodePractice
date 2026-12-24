#include "test_util.h"

#include "../../C++/0987-vertical-order-traversal-of-a-binary-tree.cpp"

// Paints values onto a dense grid of multisets and reads it column by column.
static vector<vector<int>> brute(TreeNode* root, int size) {
    vector<vector<multiset<int>>> grid(2 * size + 1, vector<multiset<int>>(size + 1));
    const function<void(TreeNode*, int, int)> paint = [&](TreeNode* node, int row, int col) {
        if (!node) return;
        grid[col][row].insert(node->val);
        paint(node->left, row + 1, col - 1);
        paint(node->right, row + 1, col + 1);
    };
    paint(root, 0, size);
    vector<vector<int>> columns;
    for (const auto& column : grid) {
        vector<int> values;
        for (const auto& cell : column) values.insert(values.end(), cell.begin(), cell.end());
        if (!values.empty()) columns.push_back(values);
    }
    return columns;
}

int main() {
    const auto check = [](TreeNode* root, const vector<vector<int>>& expected) {
        CHECK_EQ(Solution().verticalTraversal(root), expected);
        test::free_tree(root);
    };
    check(test::make_tree({3, 9, 20, nullopt, nullopt, 15, 7}), {{9}, {3, 15}, {20}, {7}});
    check(test::make_tree({1, 2, 3, 4, 5, 6, 7}), {{4}, {2}, {1, 5, 6}, {3}, {7}});
    check(test::make_tree({1, 2, 3, 4, 6, 5, 7}), {{4}, {2}, {1, 5, 6}, {3}, {7}});
    check(test::make_tree({0}), {{0}});
    for (int round = 0; round < 1500; ++round) {
        const int size = test::rand_int(1, 25);
        TreeNode* root = test::rand_tree(size, 0, round % 2 ? 5 : 1000);
        check(root, brute(root, size));
    }
    TreeNode* chain = nullptr;
    for (int i = 0; i < 1000; ++i) chain = new TreeNode(1, chain, nullptr);
    CHECK_EQ(Solution().verticalTraversal(chain).size(), size_t{1000});
    test::free_tree(chain);
    return test::finish("0987");
}
