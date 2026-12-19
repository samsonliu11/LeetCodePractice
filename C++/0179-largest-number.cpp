// Time: O(n log n * L), L = digits per number
// Space: O(n * L)
// Topic: Greedy, Sorting

class Solution {
public:
    string largestNumber(vector<int>& nums) {
        vector<string> parts;
        for (int x : nums) parts.push_back(to_string(x));
        // a before b exactly when ab > ba; this order is transitive, so sorting is valid.
        sort(parts.begin(), parts.end(), [](const string& a, const string& b) { return a + b > b + a; });
        if (parts[0] == "0") return "0";
        string result;
        for (const auto& p : parts) result += p;
        return result;
    }
};
