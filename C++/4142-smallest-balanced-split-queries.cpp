// Time: O(n + a^4 + q) for alphabet size a
// Space: O(a^2) excluding the output
// Topic: String, Counting, Hash Table
class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& queries) {
        const int n = s.size();
        array<int, 26> first, last;
        first.fill(n);
        last.fill(-1);
        for (int i = 0; i < n; ++i) {
            first[s[i] - 'a'] = min(first[s[i] - 'a'], i);
            last[s[i] - 'a'] = i;
        }
        // Counts change only at a first or last occurrence, so other splits repeat an earlier one.
        vector<int> splits{0};
        for (int c = 0; c < 26; ++c) splits.insert(splits.end(), {first[c], last[c]});
        sort(splits.begin(), splits.end());
        array<array<int, 26>, 26> best;
        for (auto& row : best) row.fill(-1);
        for (int low = 0; low < 26; ++low) {
            for (const int i : splits) {
                if (i < 0 || i + 1 >= n) continue;
                for (int high = low, balance = 0; high < 26; ++high) {
                    balance += (first[high] <= i) - (last[high] > i);
                    if (balance == 0 && best[low][high] < 0) best[low][high] = i;
                }
            }
        }
        vector<int> answer;
        answer.reserve(queries.size());
        for (const string& query : queries) answer.push_back(best[query[0] - 'a'][query[1] - 'a']);
        return answer;
    }
};
