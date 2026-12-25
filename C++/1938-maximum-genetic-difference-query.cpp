// Time: O((n + q) log v) for values below v
// Space: O(n + q + v)
// Topic: Trie, Depth-First Search, Bit Manipulation, Tree
class Solution {
public:
    vector<int> maxGeneticDifference(vector<int>& parents, vector<vector<int>>& queries) {
        constexpr int kBits = 18;
        const int n = parents.size();
        vector<vector<int>> children(n), asked(n);
        int root = 0;
        for (int v = 0; v < n; ++v) {
            if (parents[v] < 0) root = v;
            else children[parents[v]].push_back(v);
        }
        for (size_t q = 0; q < queries.size(); ++q) asked[queries[q][0]].push_back(q);
        // Implicit binary trie: the prefix of x that drops s bits has index (2^18 + x) >> s.
        vector<int> count(2 << kBits);
        const auto change = [&](int x, int amount) {
            for (int node = (1 << kBits) + x; node > 0; node /= 2) count[node] += amount;
        };
        vector<int> answer(queries.size());
        // A node is pushed once to enter and once, complemented, to leave.
        vector<int> todo{root};
        while (!todo.empty()) {
            const int v = todo.back();
            todo.pop_back();
            if (v < 0) {
                change(~v, -1);
                continue;
            }
            change(v, 1);
            for (const int q : asked[v]) {
                const int value = queries[q][1];
                int node = 1;
                for (int bit = kBits - 1; bit >= 0; --bit) {
                    const int wanted = 2 * node + (~value >> bit & 1);
                    node = count[wanted] ? wanted : wanted ^ 1;
                }
                answer[q] = (node - (1 << kBits)) ^ value;
            }
            todo.push_back(~v);
            todo.insert(todo.end(), children[v].begin(), children[v].end());
        }
        return answer;
    }
};
