// Time: O(n)
// Space: O(n)
// Topic: Tree, Dynamic Programming
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        struct Entry {
            const TreeNode* node;
            int parent;
            // The two best non-negative downward sums among the children.
            int longest = 0, second = 0;
        };
        // Parents precede children, so a reverse scan is a postorder without recursion.
        vector<Entry> order{{root, -1}};
        for (size_t i = 0; i < order.size(); ++i) {
            const TreeNode* node = order[i].node;
            for (const TreeNode* child : {node->left, node->right}) {
                if (child) order.push_back({child, static_cast<int>(i)});
            }
        }
        int best = INT_MIN;
        for (size_t i = order.size(); i-- > 0;) {
            const Entry& entry = order[i];
            best = max(best, entry.node->val + entry.longest + entry.second);
            const int gain = entry.node->val + entry.longest;
            if (entry.parent < 0) continue;
            Entry& parent = order[entry.parent];
            if (gain > parent.longest) {
                parent.second = exchange(parent.longest, gain);
            } else {
                parent.second = max(parent.second, gain);
            }
        }
        return best;
    }
};
