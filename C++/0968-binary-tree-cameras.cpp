// Time: O(n)
// Space: O(h) for tree height h
// Topic: Tree, Greedy, Depth-First Search
class Solution {
public:
    int minCameraCover(TreeNode* root) {
        int cameras = 0;
        if (place(root, cameras) == State::kUncovered) ++cameras;
        return cameras;
    }

private:
    enum class State { kUncovered, kCovered, kCamera };

    static State place(const TreeNode* node, int& cameras) {
        if (!node) return State::kCovered;
        const State left = place(node->left, cameras), right = place(node->right, cameras);
        // Covering a child from its parent dominates every lower placement.
        if (left == State::kUncovered || right == State::kUncovered) {
            ++cameras;
            return State::kCamera;
        }
        return left == State::kCamera || right == State::kCamera ? State::kCovered : State::kUncovered;
    }
};
