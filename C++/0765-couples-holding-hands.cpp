// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Union-Find, Graph, Greedy
class Solution {
public:
    int minSwapsCouples(vector<int>& row) {
        vector<int> parent(row.size() / 2);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        int swaps = 0;
        // Each sofa links two couples; every link that merges components costs one swap.
        for (size_t i = 0; i < row.size(); i += 2) {
            const int a = find(row[i] / 2), b = find(row[i + 1] / 2);
            if (a == b) continue;
            parent[a] = b;
            ++swaps;
        }
        return swaps;
    }
};
