// Time: O(n)
// Space: O(n)
// Topic: Tree, Serialization, Stack
class Codec {
public:
    // Preorder values, each closed by a letter: a = leaf, b = left only, c = right only, d = both.
    string serialize(TreeNode* root) {
        string data;
        vector<const TreeNode*> pending;
        if (root) pending.push_back(root);
        while (!pending.empty()) {
            const TreeNode* node = pending.back();
            pending.pop_back();
            data += to_string(node->val);
            data += static_cast<char>('a' + (node->left != nullptr) + 2 * (node->right != nullptr));
            if (node->right) pending.push_back(node->right);
            if (node->left) pending.push_back(node->left);
        }
        return data;
    }

    // The caller owns the returned tree.
    TreeNode* deserialize(string data) {
        TreeNode* root = nullptr;
        // Child slots still to be filled, next one on top.
        vector<TreeNode**> slots{&root};
        for (const char* at = data.c_str(); *at;) {
            char* end = nullptr;
            TreeNode* node = new TreeNode(static_cast<int>(strtol(at, &end, 10)));
            *slots.back() = node;
            slots.pop_back();
            const int children = *end - 'a';
            if (children & 2) slots.push_back(&node->right);
            if (children & 1) slots.push_back(&node->left);
            at = end + 1;
        }
        return root;
    }
};
