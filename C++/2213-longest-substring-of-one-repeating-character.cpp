// Time: O((n + q) log n)
// Space: O(n)
// Topic: Segment Tree, String
class Solution {
public:
    vector<int> longestRepeating(string s, string queryCharacters, vector<int>& queryIndices) {
        int size = 1;
        while (size < static_cast<int>(s.size())) size *= 2;
        // Padding leaves have empty runs, so they never extend a real one.
        vector<Run> tree(2 * size, Run{0, 0, 0});
        fill_n(tree.begin() + size, s.size(), Run{1, 1, 1});
        s.resize(size);
        const auto refresh = [&](int node, int middle, int half) {
            const Run &a = tree[2 * node], &b = tree[2 * node + 1];
            const bool joined = s[middle - 1] == s[middle];
            tree[node].prefix = a.prefix == half && joined ? half + b.prefix : a.prefix;
            tree[node].suffix = b.suffix == half && joined ? half + a.suffix : b.suffix;
            tree[node].best = max({a.best, b.best, joined ? a.suffix + b.prefix : 0});
        };
        for (int half = 1, count = size / 2; count > 0; half *= 2, count /= 2) {
            for (int i = 0; i < count; ++i) refresh(count + i, (2 * i + 1) * half, half);
        }

        vector<int> lengths;
        for (size_t q = 0; q < queryIndices.size(); ++q) {
            const int index = queryIndices[q];
            s[index] = queryCharacters[q];
            for (int node = (index + size) / 2, half = 1; node > 0; node /= 2, half *= 2) {
                refresh(node, index / (2 * half) * 2 * half + half, half);
            }
            lengths.push_back(tree[1].best);
        }
        return lengths;
    }

private:
    struct Run {
        int prefix, suffix, best;
    };
};
