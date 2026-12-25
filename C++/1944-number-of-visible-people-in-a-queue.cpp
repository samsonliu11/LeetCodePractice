// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Array
class Solution {
public:
    vector<int> canSeePersonsCount(vector<int>& heights) {
        const int n = heights.size();
        vector<int> answer(n), visible;
        // `visible` holds the people to the right who are not hidden, the nearest and lowest last.
        for (int i = n - 1; i >= 0; --i) {
            // Everyone lower is seen, but hidden from the others behind person i.
            while (!visible.empty() && visible.back() < heights[i]) {
                visible.pop_back();
                ++answer[i];
            }
            // The first taller person is seen as well and blocks the rest.
            if (!visible.empty()) ++answer[i];
            visible.push_back(heights[i]);
        }
        return answer;
    }
};
