// Time: O(log(a + b))
// Space: O(1)
// Topic: Binary Search, Math
class Solution {
public:
    int nthMagicalNumber(int n, int a, int b) {
        const long long period = lcm<long long>(a, b);
        // The pattern of magical numbers repeats after every common multiple.
        const long long perPeriod = period / a + period / b - 1;
        const long long remaining = n % perPeriod;
        long long low = 0, high = period;
        while (low < high) {
            const long long middle = (low + high) / 2;
            if (middle / a + middle / b - middle / period >= remaining) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        return static_cast<int>((n / perPeriod * period + low) % 1000000007);
    }
};
