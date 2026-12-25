// Time: O(n * log k + q * sqrt(k)) for q queries with lengths n and products k
// Space: O(n * log k)
// Topic: Math, Combinatorics, Number Theory
class Solution {
public:
    vector<int> waysToFillArray(vector<vector<int>>& queries) {
        constexpr int mod = 1000000007, max_length = 10000, max_exponent = 13;
        // spread[e][n]: ways to split e equal prime factors among n places, C(n + e - 1, e).
        vector<vector<int>> spread(max_exponent + 1, vector<int>(max_length + 1));
        fill(spread[0].begin(), spread[0].end(), 1);
        for (int e = 1; e <= max_exponent; ++e) {
            for (int n = 1; n <= max_length; ++n) {
                spread[e][n] = (spread[e][n - 1] + spread[e - 1][n]) % mod;
            }
        }
        vector<int> answer;
        for (const auto& query : queries) {
            const int length = query[0];
            int rest = query[1];
            long long ways = 1;
            // Different primes are distributed independently.
            for (int prime = 2; prime * prime <= rest; ++prime) {
                int exponent = 0;
                for (; rest % prime == 0; rest /= prime) ++exponent;
                ways = ways * spread[exponent][length] % mod;
            }
            if (rest > 1) ways = ways * length % mod;
            answer.push_back(static_cast<int>(ways));
        }
        return answer;
    }
};
