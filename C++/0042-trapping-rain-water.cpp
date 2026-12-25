// Time: O(n)
// Space: O(1)
// Topic: Two Pointers, Array
class Solution {
public:
    int trap(vector<int>& height) {
        int water = 0, left_wall = 0, right_wall = 0;
        for (int left = 0, right = static_cast<int>(height.size()) - 1; left <= right;) {
            // The lower wall limits the level on its side, whatever lies between the pointers.
            if (left_wall <= right_wall) {
                left_wall = max(left_wall, height[left]);
                water += left_wall - height[left++];
            } else {
                right_wall = max(right_wall, height[right]);
                water += right_wall - height[right--];
            }
        }
        return water;
    }
};
