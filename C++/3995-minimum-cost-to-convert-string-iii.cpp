// Time: O(n * r * l / w) for r rules of length l and word size w, plus O(n * r)
// Space: O(a * n / w) for alphabet size a
// Topic: Dynamic Programming, String Matching, Bit Manipulation, String
class Solution {
public:
    int minCost(string source, string target, vector<vector<string>>& rules, vector<int>& costs) {
        const int n = source.size(), r = rules.size();
        using Bits = bitset<5000>;
        vector<Bits> from(26), into(26);
        for (int i = 0; i < n; ++i) {
            from[source[i] - 'a'].set(i);
            into[target[i] - 'a'].set(i);
        }
        // fits[k]: starts where rule k matches the source and writes the target.
        vector<Bits> fits(r);
        vector<int> price(costs);
        for (int k = 0; k < r; ++k) {
            const string &pattern = rules[k][0], &replacement = rules[k][1];
            fits[k].set();
            for (size_t j = 0; j < pattern.size(); ++j) {
                fits[k] &= into[replacement[j] - 'a'] >> j;
                if (pattern[j] == '*') ++price[k];
                else fits[k] &= from[pattern[j] - 'a'] >> j;
            }
        }
        vector<int> best(n + 21, INT_MAX);
        best[0] = 0;
        for (int i = 0; i < n; ++i) {
            if (best[i] == INT_MAX) continue;
            if (source[i] == target[i]) best[i + 1] = min(best[i + 1], best[i]);
            for (int k = 0; k < r; ++k) {
                if (!fits[k][i]) continue;
                int& end = best[i + rules[k][0].size()];
                end = min(end, best[i] + price[k]);
            }
        }
        return best[n] == INT_MAX ? -1 : best[n];
    }
};
