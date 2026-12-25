// Time: O(26 * n)
// Space: O(n)
// Topic: Tree, Bitmask, Hash Table, Counting
class Solution {
public:
    long long countPalindromePaths(vector<int>& parent, string s) {
        const int n = parent.size();
        vector<vector<int>> children(n);
        for (int v = 1; v < n; ++v) children[parent[v]].push_back(v);
        // Parity of each letter on the path from the root.
        vector<int> mask(n), order{0};
        unordered_map<int, int> seen;
        seen.reserve(2 * n);
        long long pairs = 0;
        for (int i = 0; i < n; ++i) {
            const int v = order[i];
            if (v) mask[v] = mask[parent[v]] ^ 1 << (s[v] - 'a');
            const auto add = [&](int key) {
                const auto found = seen.find(key);
                if (found != seen.end()) pairs += found->second;
            };
            add(mask[v]);
            for (int letter = 0; letter < 26; ++letter) add(mask[v] ^ 1 << letter);
            ++seen[mask[v]];
            for (const int child : children[v]) order.push_back(child);
        }
        return pairs;
    }
};
