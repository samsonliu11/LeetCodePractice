// Time: O(n log p) for the modulus p
// Space: O(n)
// Topic: Monotonic Stack, Combinatorics, Tree, Math
class Solution {
public:
    int numOfWays(vector<int>& nums) {
        const int n = nums.size();
        vector<int> when(n + 2, -1), left(n + 2), stack{0};
        for (int i = 0; i < n; ++i) when[nums[i]] = i;
        long long orders = 1, sizes = 1;
        // The subtree of a value spans all neighbouring values inserted after it.
        for (int value = 1; value <= n + 1; ++value) {
            while (when[stack.back()] > when[value]) {
                sizes = sizes * (value - left[stack.back()] - 1) % kMod;
                stack.pop_back();
            }
            left[value] = stack.back();
            stack.push_back(value);
            if (value <= n) orders = orders * value % kMod;
        }
        // Orders in which every node precedes its subtree: n! / product of subtree sizes.
        return static_cast<int>((orders * power(sizes, kMod - 2) + kMod - 1) % kMod);
    }

private:
    static constexpr long long kMod = 1'000'000'007;

    static long long power(long long base, long long exponent) {
        long long result = 1;
        for (; exponent; exponent /= 2, base = base * base % kMod) {
            if (exponent % 2) result = result * base % kMod;
        }
        return result;
    }
};
