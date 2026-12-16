// Time: O(n log log n)
// Space: O(n)
// Topic: Number Theory

class Solution {
public:
    int countPrimes(int n) {
        if (n <= 2) return 0;
        // Sieve odd numbers only: index i stands for 2 * i + 1.
        const int half = n / 2;
        vector<char> composite(half, 0);
        int count = 1;
        for (int i = 1; i < half; ++i) {
            if (composite[i]) continue;
            ++count;
            const long long p = 2LL * i + 1;
            for (long long j = p * p / 2; j < half; j += p) composite[j] = 1;
        }
        return count;
    }
};
