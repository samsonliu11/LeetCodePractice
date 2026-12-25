// Time: O((n + q) log n * log v) for values up to v
// Space: O(n)
// Topic: Segment Tree, Number Theory, Math
class Solution {
public:
    int countGoodSubseq(vector<int>& nums, int p, vector<vector<int>>& queries) {
        const int n = nums.size();
        // Segment tree of gcds over multiples of p; other elements count as 0.
        vector<int> tree(2 * n);
        int multiples = 0, good = 0;
        for (int i = 0; i < n; ++i) {
            if (nums[i] % p) continue;
            tree[n + i] = nums[i];
            ++multiples;
        }
        for (int v = n - 1; v > 0; --v) tree[v] = gcd(tree[2 * v], tree[2 * v + 1]);
        for (const auto& query : queries) {
            int v = n + query[0];
            multiples -= tree[v] > 0;
            tree[v] = query[1] % p ? 0 : query[1];
            multiples += tree[v] > 0;
            while (v /= 2) tree[v] = gcd(tree[2 * v], tree[2 * v + 1]);
            if (tree[1] != p) continue;
            // Seven elements suffice to reach the gcd: values up to 5e4 have at most 6 prime factors.
            good += multiples < n || n > 7 || spare(tree, n, p);
        }
        return good;
    }

private:
    static bool spare(const vector<int>& tree, int n, int p) {
        for (int skip = 0; skip < n; ++skip) {
            int rest = 0;
            for (int i = 0; i < n; ++i) rest = i == skip ? rest : gcd(rest, tree[n + i]);
            if (rest == p) return true;
        }
        return false;
    }
};
