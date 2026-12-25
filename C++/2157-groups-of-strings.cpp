// Time: O(26 * w log(26 * w)) for w words
// Space: O(26 * w)
// Topic: Union-Find, Bitmask, Sorting
class Solution {
public:
    vector<int> groupStrings(vector<string>& words) {
        const int n = words.size();
        // A key is a letter set or that set with one letter removed; words sharing a key connect.
        vector<pair<int, int>> keys;
        keys.reserve(n * 27);
        for (int i = 0; i < n; ++i) {
            int mask = 0;
            for (const char c : words[i]) mask |= 1 << (c - 'a');
            keys.emplace_back(mask, i);
            for (int rest = mask; rest; rest &= rest - 1) keys.emplace_back(mask ^ (rest & -rest), i);
        }
        sort(keys.begin(), keys.end());
        vector<int> parent(n), size(n, 1);
        iota(parent.begin(), parent.end(), 0);
        const auto find = [&](int x) {
            while (parent[x] != x) x = parent[x] = parent[parent[x]];
            return x;
        };
        int groups = n, largest = 1;
        for (size_t i = 1; i < keys.size(); ++i) {
            if (keys[i].first != keys[i - 1].first) continue;
            int a = find(keys[i].second), b = find(keys[i - 1].second);
            if (a == b) continue;
            if (size[a] < size[b]) swap(a, b);
            parent[b] = a;
            size[a] += size[b];
            largest = max(largest, size[a]);
            --groups;
        }
        return {groups, largest};
    }
};
