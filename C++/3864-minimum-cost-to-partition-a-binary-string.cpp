// Time: O(n)
// Space: O(n)
// Topic: Divide and Conquer, Prefix Sum, Recursion
class Solution {
public:
    long long minCost(string s, int encCost, int flatCost) {
        const int n = s.size();
        vector<int> ones(n + 1);
        for (int i = 0; i < n; ++i) ones[i + 1] = ones[i] + (s[i] == '1');
        const function<long long(int, int)> best = [&](int from, int size) -> long long {
            const long long sensitive = ones[from + size] - ones[from];
            // Splitting an insensitive segment only adds flat costs.
            if (!sensitive) return flatCost;
            const long long whole = size * sensitive * encCost;
            if (size % 2) return whole;
            return min(whole, best(from, size / 2) + best(from + size / 2, size / 2));
        };
        return best(0, n);
    }
};
