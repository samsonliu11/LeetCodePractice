// Time: O(n + q log n)
// Space: O(n)
// Topic: Sliding Window, Prefix Sum, Binary Search, String
class Solution {
public:
    vector<long long> countKConstraintSubstrings(string s, int k, vector<vector<int>>& queries) {
        const int n = s.size();
        // reach[r]: smallest valid start for end r; total: valid substrings ending before r.
        vector<int> reach(n);
        vector<long long> total(n + 1);
        array<int, 2> count{};
        for (int r = 0, l = 0; r < n; ++r) {
            ++count[s[r] - '0'];
            while (min(count[0], count[1]) > k) --count[s[l++] - '0'];
            reach[r] = l;
            total[r + 1] = total[r] + r - l + 1;
        }
        vector<long long> answer;
        answer.reserve(queries.size());
        for (const auto& query : queries) {
            const int l = query[0], r = query[1];
            // Up to split every start from l on is valid; afterwards reach decides alone.
            const int split = upper_bound(reach.begin() + l, reach.begin() + r + 1, l) - reach.begin();
            const long long size = split - l;
            answer.push_back(size * (size + 1) / 2 + total[r + 1] - total[split]);
        }
        return answer;
    }
};
