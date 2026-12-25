// Time: O(p * min(y * q, lcm(p, q))) for lengths p = |a|, q = |b|
// Space: O(1)
// Topic: String Matching, Number Theory, String
class Solution {
public:
    bool repeatedStringMatch(string a, string b, int x, int y) {
        const long long p = a.size(), q = b.size(), need = q * y, room = p * x;
        // Beyond a common period the comparison only repeats itself.
        const long long period = min(need, p / gcd(p, q) * q);
        for (long long start = 0; start < p && start + need <= room; ++start) {
            long long i = 0;
            while (i < period && a[(start + i) % p] == b[i % q]) ++i;
            if (i == period) return true;
        }
        return false;
    }
};
