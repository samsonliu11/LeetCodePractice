// Time: O(n * k)
// Space: O(n * k)
// Topic: Dynamic Programming, Greedy, Digit DP, Math
class Solution {
public:
    string largestPalindrome(int n, int k) {
        const int half = (n + 1) / 2;
        vector<int> power(n, 1 % k);
        for (int i = 1; i < n; ++i) power[i] = power[i - 1] * 10 % k;
        // Weight of the digit at place i together with its mirror image.
        const auto weight = [&](int i) { return i == n - 1 - i ? power[i] : (power[i] + power[n - 1 - i]) % k; };
        // inner[i]: bit r is set if the digits from place i inwards can contribute remainder r.
        vector<int> inner(half + 1);
        inner[half] = 1;
        for (int i = half - 1; i >= 0; --i) {
            for (int digit = 0; digit < 10; ++digit) {
                const int shift = digit * weight(i) % k;
                for (int r = 0; r < k; ++r) {
                    if (inner[i + 1] >> r & 1) inner[i] |= 1 << (r + shift) % k;
                }
            }
        }
        string text(n, '0');
        for (int i = 0, rest = 0; i < half; ++i) {
            int digit = 9;
            const auto need = [&] { return (rest + (k - digit) % k * weight(i) + 9 * k * k) % k; };
            while (!(inner[i + 1] >> need() & 1)) --digit;
            rest = need();
            text[i] = text[n - 1 - i] = static_cast<char>('0' + digit);
        }
        return text;
    }
};
