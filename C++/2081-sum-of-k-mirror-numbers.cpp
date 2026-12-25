// Time: O(p * log x) for p decimal palindromes up to the answer x
// Space: O(log x)
// Topic: Math, Enumeration
class Solution {
public:
    long long kMirror(int k, int n) {
        long long sum = 0;
        for (long long low = 1;; low *= 10) {
            // Halves from low to 10 * low - 1 give the odd lengths first, then the even ones.
            for (const bool odd : {true, false}) {
                for (long long half = low; half < 10 * low; ++half) {
                    long long x = half;
                    for (long long rest = odd ? half / 10 : half; rest; rest /= 10) x = 10 * x + rest % 10;
                    if (!mirrored(x, k)) continue;
                    sum += x;
                    if (--n == 0) return sum;
                }
            }
        }
    }

private:
    static bool mirrored(long long x, int k) {
        long long reversed = 0;
        for (long long rest = x; rest; rest /= k) reversed = reversed * k + rest % k;
        return reversed == x;
    }
};
