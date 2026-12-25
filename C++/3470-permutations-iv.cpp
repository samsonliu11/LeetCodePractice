// Time: O(n^2)
// Space: O(n)
// Topic: Combinatorics, Math, Enumeration
class Solution {
public:
    vector<int> permute(int n, long long k) {
        constexpr long long kMany = 2e18;
        // block[i]: completions once only i numbers are left, saturated.
        vector<long long> block(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            // The two parities have i / 2 and (i + 1) / 2 numbers left.
            const int grown = (i + 1) / 2;
            block[i] = block[i - 1] > kMany / grown ? kMany : block[i - 1] * grown;
        }
        --k;
        vector<int> pools[2];
        for (int x = 1; x <= n; ++x) pools[x % 2].push_back(x);
        vector<int> order;
        // With n even either parity may start, so the first number is any of 1 .. n.
        const long long first = k / block[n - 1];
        if (first >= (n % 2 ? (n + 1) / 2 : n)) return {};
        order.push_back(n % 2 ? 2 * static_cast<int>(first) + 1 : static_cast<int>(first) + 1);
        k %= block[n - 1];
        auto& used = pools[order[0] % 2];
        used.erase(find(used.begin(), used.end(), order[0]));
        for (int left = n - 1; left > 0; --left) {
            auto& pool = pools[1 - order.back() % 2];
            const auto pick = pool.begin() + k / block[left - 1];
            k %= block[left - 1];
            order.push_back(*pick);
            pool.erase(pick);
        }
        return order;
    }
};
