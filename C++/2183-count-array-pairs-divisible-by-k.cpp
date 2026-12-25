// Time: O(n log k + d^2) for d divisors of k
// Space: O(d)
// Topic: Number Theory, Counting, Hash Table
class Solution {
public:
    long long countPairs(vector<int>& nums, int k) {
        // Only the common divisor with k matters.
        map<long long, long long> count;
        for (const int x : nums) ++count[gcd(x, k)];
        long long pairs = 0;
        for (auto a = count.begin(); a != count.end(); ++a) {
            if (a->first * a->first % k == 0) pairs += a->second * (a->second - 1) / 2;
            for (auto b = next(a); b != count.end(); ++b) {
                if (a->first * b->first % k == 0) pairs += a->second * b->second;
            }
        }
        return pairs;
    }
};
