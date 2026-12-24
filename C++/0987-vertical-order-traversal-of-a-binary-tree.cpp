// Time: O(n log n)
// Space: O(n)
// Topic: Tree, Sorting
class Solution {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        vector<tuple<int, int, int>> cells;
        vector<tuple<const TreeNode*, int, int>> pending{{root, 0, 0}};
        while (!pending.empty()) {
            const auto [node, row, col] = pending.back();
            pending.pop_back();
            cells.emplace_back(col, row, node->val);
            if (node->left) pending.emplace_back(node->left, row + 1, col - 1);
            if (node->right) pending.emplace_back(node->right, row + 1, col + 1);
        }
        // Tuple order is exactly column, then row, then value.
        sort(cells.begin(), cells.end());
        vector<vector<int>> columns;
        int previous = INT_MIN;
        for (const auto& [col, row, value] : cells) {
            if (col != previous) columns.emplace_back();
            previous = col;
            columns.back().push_back(value);
        }
        return columns;
    }
};
