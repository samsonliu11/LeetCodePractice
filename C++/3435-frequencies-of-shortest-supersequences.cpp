// Time: O(2^c * c) for c distinct letters
// Space: O(2^c)
// Topic: Topological Sort, Bitmask, Enumeration, String
class Solution {
public:
    vector<vector<int>> supersequences(vector<string>& words) {
        string letters;
        for (const string& word : words) letters += word;
        sort(letters.begin(), letters.end());
        letters.erase(unique(letters.begin(), letters.end()), letters.end());
        const int c = letters.size();
        vector<int> successors(c);
        for (const string& word : words) {
            successors[letters.find(word[0])] |= 1 << letters.find(word[1]);
        }
        // A letter set can appear once each iff its word graph is acyclic; the others appear twice.
        vector<char> acyclic(1 << c);
        acyclic[0] = 1;
        int most = 0;
        for (int mask = 1; mask < 1 << c; ++mask) {
            for (int v = 0; v < c && !acyclic[mask]; ++v) {
                // A sink can always be placed last.
                acyclic[mask] = (mask >> v & 1) && !(successors[v] & mask) && acyclic[mask ^ (1 << v)];
            }
            if (acyclic[mask]) most = max(most, static_cast<int>(bitset<16>(mask).count()));
        }
        vector<vector<int>> freqs;
        for (int mask = 0; mask < 1 << c; ++mask) {
            if (!acyclic[mask] || static_cast<int>(bitset<16>(mask).count()) != most) continue;
            vector<int> freq(26);
            for (int v = 0; v < c; ++v) freq[letters[v] - 'a'] = mask >> v & 1 ? 1 : 2;
            freqs.push_back(freq);
        }
        return freqs;
    }
};
