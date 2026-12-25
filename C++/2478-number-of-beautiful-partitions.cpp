// Time: O(n * k)
// Space: O(n)
// Topic: Dynamic Programming, Prefix Sum, String
class Solution {
public:
    int beautifulPartitions(string s, int k, int minLength) {
        constexpr int kMod = 1'000'000'007;
        const int n = s.size();
        const auto prime = [&](int i) { return s[i] == '2' || s[i] == '3' || s[i] == '5' || s[i] == '7'; };
        if (!prime(0) || prime(n - 1)) return 0;
        // border[i]: a part may end before i and the next one start at i.
        vector<char> border(n + 1);
        border[0] = border[n] = 1;
        for (int i = 1; i < n; ++i) border[i] = !prime(i - 1) && prime(i);
        vector<int> ways(n + 1);
        ways[0] = 1;
        for (int part = 0; part < k; ++part) {
            vector<int> next(n + 1);
            for (int i = minLength, sum = 0; i <= n; ++i) {
                sum = (sum + ways[i - minLength]) % kMod;
                if (border[i]) next[i] = sum;
            }
            ways.swap(next);
        }
        return ways[n];
    }
};
