// Time: O(a * n) for alphabet size a
// Space: O(n)
// Topic: Sliding Window, Counting, String
class Solution {
public:
    int countCompleteSubstrings(string word, int k) {
        const int n = word.size();
        int total = 0;
        for (int start = 0, end; start < n; start = end) {
            for (end = start + 1; end < n && abs(word[end] - word[end - 1]) <= 2;) ++end;
            for (int letters = 1; letters <= 26 && letters * static_cast<long long>(k) <= end - start; ++letters) {
                const int size = letters * k;
                array<int, 26> count{};
                int exact = 0;
                const auto change = [&](char c, int by) {
                    int& times = count[c - 'a'];
                    exact -= times == k;
                    times += by;
                    exact += times == k;
                };
                for (int i = start; i < end; ++i) {
                    change(word[i], 1);
                    if (i - start >= size) change(word[i - size], -1);
                    // letters * k characters are used up by the exact ones.
                    total += exact == letters;
                }
            }
        }
        return total;
    }
};
