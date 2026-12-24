// Time: O(L) for traversal length L
// Space: O(h) for tree height h
// Topic: Tree, Stack, Parsing
class Solution {
public:
    TreeNode* recoverFromPreorder(string traversal) {
        // path[d] is the most recent node at depth d.
        vector<TreeNode*> path;
        const int length = traversal.size();
        for (int at = 0; at < length;) {
            size_t depth = 0;
            for (; traversal[at] == '-'; ++at) ++depth;
            int value = 0;
            for (; at < length && traversal[at] != '-'; ++at) value = value * 10 + (traversal[at] - '0');
            TreeNode* node = new TreeNode(value);
            path.resize(depth);
            if (depth > 0) {
                TreeNode* parent = path.back();
                (parent->left ? parent->right : parent->left) = node;
            }
            path.push_back(node);
        }
        return path[0];
    }
};
