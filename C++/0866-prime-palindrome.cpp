// Time: O(sqrt(N) * N^(1/4)) where N is the answer
// Space: O(1)
// Topic: Number Theory

class Solution {
public:
    int primePalindrome(int n) {
        // Every even-length palindrome is divisible by 11, so only 11 and odd lengths matter.
        if (n <= 11) {
            for (int p : {2, 3, 5, 7, 11})
                if (p >= n) return p;
        }
        for (int half = 1; half < 100000; ++half) {
            const string s = to_string(half);
            const string t = s + string(s.rbegin() + 1, s.rend());
            const long long value = stoll(t);
            if (value >= n && isPrime(value)) return static_cast<int>(value);
        }
        return -1;
    }

private:
    static bool isPrime(long long x) {
        if (x < 2) return false;
        if (x % 2 == 0) return x == 2;
        for (long long d = 3; d * d <= x; d += 2)
            if (x % d == 0) return false;
        return true;
    }
};
