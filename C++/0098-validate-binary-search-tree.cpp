// Time: O(n)
// Space: O(h)
// Topic: Trees and Binary Search Trees

// In-order values must strictly increase; comparing neighbors needs no INT_MIN/INT_MAX sentinels.
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        vector<TreeNode*> stack;
        const TreeNode* prev = nullptr;
        TreeNode* node = root;
        while (node || !stack.empty()) {
            while (node) {
                stack.push_back(node);
                node = node->left;
            }
            node = stack.back();
            stack.pop_back();
            if (prev && prev->val >= node->val) {
                return false;
            }
            prev = node;
            node = node->right;
        }
        return true;
    }
};
