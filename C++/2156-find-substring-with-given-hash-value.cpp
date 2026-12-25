// Time: O(n)
// Space: O(1) excluding the output
// Topic: Rolling Hash, Sliding Window, String
class Solution {
public:
    string subStrHash(string s, int power, int modulo, int k, int hashValue) {
        const int n = s.size();
        const auto value = [&](int i) { return static_cast<long long>(s[i] - 'a' + 1); };
        long long hash = 0, top = 1 % modulo;
        for (int i = 0; i < k; ++i) top = top * power % modulo;
        int start = 0;
        // Moving the window left multiplies by power, so no modular inverse is needed.
        for (int i = n - 1; i >= 0; --i) {
            hash = (hash * power + value(i)) % modulo;
            if (i + k < n) hash = (hash + modulo - value(i + k) * top % modulo) % modulo;
            if (i + k <= n && hash == hashValue) start = i;
        }
        return s.substr(start, k);
    }
};
