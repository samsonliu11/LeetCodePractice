// Time: O(M log log M + n log M * alpha(n)), M = max(nums)
// Space: O(M)
// Topic: Union Find, Number Theory

class Solution {
public:
    int largestComponentSize(vector<int>& nums) {
        const int limit = *max_element(nums.begin(), nums.end());
        vector<int> spf(limit + 1, 0);
        for (int i = 2; i <= limit; ++i) {
            if (spf[i]) continue;
            for (int j = i; j <= limit; j += i) {
                if (!spf[j]) spf[j] = i;
            }
        }
        const int n = nums.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        size.assign(n, 1);
        // Each prime links to the first number holding it, so a shared prime joins components.
        vector<int> owner(limit + 1, -1);
        for (int i = 0; i < n; ++i) {
            for (int x = nums[i]; x > 1;) {
                const int p = spf[x];
                while (x % p == 0) x /= p;
                if (owner[p] == -1) {
                    owner[p] = i;
                } else {
                    unite(owner[p], i);
                }
            }
        }
        return *max_element(size.begin(), size.end());
    }

private:
    vector<int> parent, size;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
};
