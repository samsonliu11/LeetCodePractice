// Time: O(n log n)
// Space: O(n)
// Topic: Dynamic Programming, Ordered Map
class Solution {
public:
    int oddEvenJumps(vector<int>& arr) {
        // Suffix values with their leftmost index and whether the end is reachable from
        // there when the next jump is odd (first) or even (second).
        map<int, pair<bool, bool>> ahead{{arr.back(), {true, true}}};
        int good = 1;
        for (int i = static_cast<int>(arr.size()) - 2; i >= 0; --i) {
            const auto above = ahead.lower_bound(arr[i]);
            const auto beyond = ahead.upper_bound(arr[i]);
            const bool odd = above != ahead.end() && above->second.second;
            const bool even = beyond != ahead.begin() && prev(beyond)->second.first;
            // Overwriting keeps the smallest index for equal values.
            ahead[arr[i]] = {odd, even};
            good += odd;
        }
        return good;
    }
};
