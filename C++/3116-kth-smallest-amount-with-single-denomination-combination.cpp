// Time: O(2^c + s * log(k * v)) for c coins, s distinct common multiples and least coin v
// Space: O(s)
// Topic: Binary Search, Inclusion-Exclusion, Number Theory
class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        const long long limit = static_cast<long long>(k) * *min_element(coins.begin(), coins.end());
        // weight[m]: signed number of coin subsets with least common multiple m.
        map<long long, long long> weight;
        for (const int coin : coins) {
            auto next = weight;
            ++next[coin];
            for (const auto& [multiple, count] : weight) {
                const long long joined = lcm(multiple, static_cast<long long>(coin));
                if (joined <= limit) next[joined] -= count;
            }
            weight.swap(next);
        }
        long long low = 1, high = limit;
        while (low < high) {
            const long long x = (low + high) / 2;
            long long amounts = 0;
            for (const auto& [multiple, count] : weight) amounts += count * (x / multiple);
            if (amounts >= k) high = x;
            else low = x + 1;
        }
        return low;
    }
};
