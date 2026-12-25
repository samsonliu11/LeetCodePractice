// Time: O(n^2 * l) for n strings of length l
// Space: O(n)
// Topic: Union-Find, String
class Solution {
public:
    int numSimilarGroups(vector<string>& strs) {
        const int n = strs.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        // For anagrams, one swap is possible exactly when at most two positions differ.
        const auto similar = [](const string& a, const string& b) {
            int different = 0;
            for (size_t i = 0; i < a.size() && different <= 2; ++i) different += a[i] != b[i];
            return different <= 2;
        };
        int groups = n;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                const int a = find(i), b = find(j);
                if (a != b && similar(strs[i], strs[j])) {
                    parent[a] = b;
                    --groups;
                }
            }
        }
        return groups;
    }
};
