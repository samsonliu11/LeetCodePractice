// Time: O((c + q) log n) for total container length c and query length q
// Space: O(c + n log n)
// Topic: Sorting, Binary Search, Sparse Table, String
class Solution {
public:
    vector<int> stringIndices(vector<string>& wordsContainer, vector<string>& wordsQuery) {
        const int n = wordsContainer.size();
        const auto preferred = [&](int a, int b) {
            const size_t first = wordsContainer[a].size(), second = wordsContainer[b].size();
            return first < second || (first == second && a < b) ? a : b;
        };
        // Reversed words in sorted order: sharing a suffix means being contiguous here.
        vector<pair<string, int>> words;
        words.reserve(n);
        for (int i = 0; i < n; ++i) words.emplace_back(string(wordsContainer[i].rbegin(), wordsContainer[i].rend()), i);
        sort(words.begin(), words.end());
        // table[p][i]: preferred word among the 2^p sorted words starting at i.
        vector<vector<int>> table(1, vector<int>(n));
        for (int i = 0; i < n; ++i) table[0][i] = words[i].second;
        for (int size = 1; 2 * size <= n; size *= 2) {
            vector<int> row(n - 2 * size + 1);
            for (size_t i = 0; i < row.size(); ++i) row[i] = preferred(table.back()[i], table.back()[i + size]);
            table.push_back(std::move(row));
        }
        vector<int> answer;
        answer.reserve(wordsQuery.size());
        for (const string& query : wordsQuery) {
            const string key(query.rbegin(), query.rend());
            const int at = lower_bound(words.begin(), words.end(), key,
                                       [](const auto& word, const string& k) { return word.first < k; }) - words.begin();
            // The longest common prefix is attained next to the insertion point.
            size_t common = 0;
            for (int i = max(at - 1, 0); i < min(at + 1, n); ++i) {
                const string& word = words[i].first;
                size_t length = 0;
                while (length < min(word.size(), key.size()) && word[length] == key[length]) ++length;
                common = max(common, length);
            }
            const auto compare = [&](const auto& word) { return word.first.compare(0, common, key, 0, common); };
            const auto first = partition_point(words.begin(), words.end(), [&](const auto& word) { return compare(word) < 0; });
            const auto last = partition_point(first, words.end(), [&](const auto& word) { return compare(word) == 0; });
            const int power = 31 - __builtin_clz(static_cast<unsigned>(last - first)), from = first - words.begin();
            answer.push_back(preferred(table[power][from], table[power][last - words.begin() - (1 << power)]));
        }
        return answer;
    }
};
