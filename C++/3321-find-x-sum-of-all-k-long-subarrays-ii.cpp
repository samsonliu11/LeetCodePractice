// Time: O(n log k)
// Space: O(k)
// Topic: Ordered Set, Sliding Window, Hash Table
class Solution {
public:
    vector<long long> findXSum(vector<int>& nums, int k, int x) {
        using Entry = pair<int, int>;  // {occurrences, value}: natural order is the ranking
        unordered_map<int, int> count;
        set<Entry> top, rest;
        long long sum = 0;
        const auto move_up = [&](Entry entry) {
            top.insert(entry);
            sum += static_cast<long long>(entry.first) * entry.second;
        };
        const auto move_out = [&](Entry entry) {
            sum -= static_cast<long long>(entry.first) * entry.second;
            top.erase(entry);
        };
        const auto change = [&](int value, int delta) {
            int& times = count[value];
            const Entry before{times, value}, after{times += delta, value};
            if (top.count(before)) move_out(before);
            else rest.erase(before);
            // Route the entry through rest, then restore: top holds the x best entries.
            if (times > 0) rest.insert(after);
            else count.erase(value);
            if (!top.empty() && !rest.empty() && *top.begin() < *rest.rbegin()) {
                rest.insert(*top.begin());
                move_out(*top.begin());
            }
            while (static_cast<int>(top.size()) < x && !rest.empty()) {
                move_up(*rest.rbegin());
                rest.erase(prev(rest.end()));
            }
        };
        vector<long long> answer;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            change(nums[i], 1);
            if (i >= k) change(nums[i - k], -1);
            if (i >= k - 1) answer.push_back(sum);
        }
        return answer;
    }
};
