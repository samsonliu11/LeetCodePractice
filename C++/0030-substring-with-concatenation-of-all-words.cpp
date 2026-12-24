// Time: O(n * w + m * w) for m words of length w
// Space: O(n + m * w)
// Topic: Sliding Window, Hash Table
class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        const int n = s.size(), width = words[0].size(), count = words.size();
        if (static_cast<long long>(width) * count > n) return {};
        unordered_map<string_view, int> ids;
        vector<int> required;
        for (const string& word : words) {
            const int id = ids.emplace(word, ids.size()).first->second;
            if (id == static_cast<int>(required.size())) required.push_back(0);
            ++required[id];
        }
        // token[i] identifies the word starting at i, or -1.
        vector<int> token(n - width + 1, -1);
        const string_view view(s);
        for (int i = 0; i + width <= n; ++i) {
            const auto it = ids.find(view.substr(i, width));
            if (it != ids.end()) token[i] = it->second;
        }

        vector<int> starts;
        for (int offset = 0; offset < width; ++offset) {
            vector<int> spare = required;
            int left = offset;
            for (int right = offset; right + width <= n; right += width) {
                if (token[right] < 0) {
                    for (; left < right; left += width) ++spare[token[left]];
                    left = right + width;
                    continue;
                }
                --spare[token[right]];
                // Drop words until the newest one no longer exceeds its quota.
                for (; spare[token[right]] < 0; left += width) ++spare[token[left]];
                if (right + width - left == width * count) starts.push_back(left);
            }
        }
        return starts;
    }
};
