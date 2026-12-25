// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack, Arrays
class Solution {
public:
    vector<int> secondGreaterElement(vector<int>& nums) {
        const int n = nums.size();
        vector<int> answer(n, -1), first, second;
        for (int i = 0; i < n; ++i) {
            // Elements in second have met one greater value, those in first none.
            while (!second.empty() && nums[second.back()] < nums[i]) {
                answer[second.back()] = nums[i];
                second.pop_back();
            }
            auto from = first.end();
            while (from != first.begin() && nums[*prev(from)] < nums[i]) --from;
            // Moving the popped block as a whole keeps second falling too.
            second.insert(second.end(), from, first.end());
            first.erase(from, first.end());
            first.push_back(i);
        }
        return answer;
    }
};
