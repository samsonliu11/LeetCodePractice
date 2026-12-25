// Time: O(k^n)
// Space: O(k^(n - 1))
// Topic: Graph, Eulerian Path, Greedy
class Solution {
public:
    string crackSafe(int n, int k) {
        int suffixes = 1;
        for (int i = 1; i < n; ++i) suffixes *= k;
        // unused[v]: digits still to be typed after suffix v, taken from the highest down to 0.
        vector<int> unused(suffixes, k);
        string keys(n - 1, '0');
        // Digit 0 is the last exit everywhere, which leads every suffix back to 0...0;
        // the walk can therefore only stop there once all k^n combinations are used.
        for (int suffix = 0; unused[suffix] > 0;) {
            const int digit = --unused[suffix];
            keys += static_cast<char>('0' + digit);
            suffix = (suffix * k + digit) % suffixes;
        }
        return keys;
    }
};
