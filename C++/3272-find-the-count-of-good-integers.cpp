// Time: O(10^(n/2) * n)
// Space: O(10^(n/2))
// Topic: Combinatorics, Enumeration, Hash Table
class Solution {
public:
    long long countGoodIntegers(int n, int k) {
        vector<long long> factorial(n + 1, 1);
        for (int i = 1; i <= n; ++i) factorial[i] = factorial[i - 1] * i;
        int low = 1;
        for (int i = 1; i < (n + 1) / 2; ++i) low *= 10;
        set<string> seen;
        long long total = 0;
        for (int half = low; half < 10 * low; ++half) {
            string text = to_string(half);
            text.append(text.rbegin() + n % 2, text.rend());
            if (stoll(text) % k) continue;
            sort(text.begin(), text.end());
            if (!seen.insert(text).second) continue;
            // Arrangements of the digits, less those that start with zero.
            const int zeros = count(text.begin(), text.end(), '0');
            long long ways = (n - zeros) * factorial[n - 1];
            for (char digit = '0'; digit <= '9'; ++digit) ways /= factorial[count(text.begin(), text.end(), digit)];
            total += ways;
        }
        return total;
    }
};
