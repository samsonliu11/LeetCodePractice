// Time: O(d) construction for total dictionary length d, O(w) per call for word length w
// Space: O(d)
// Topic: Design, Hash Table, String
class Encrypter {
public:
    Encrypter(vector<char>& keys, vector<string>& values, vector<string>& dictionary) {
        for (size_t i = 0; i < keys.size(); ++i) code_[keys[i] - 'a'] = values[i];
        // A text decrypts to a word exactly when the word encrypts to the text.
        for (const string& word : dictionary) {
            string text = encrypt(word);
            if (!text.empty()) ++originals_[std::move(text)];
        }
    }

    string encrypt(string word1) {
        string text;
        text.reserve(2 * word1.size());
        for (const char c : word1) {
            const string& pair = code_[c - 'a'];
            if (pair.empty()) return "";
            text += pair;
        }
        return text;
    }

    int decrypt(string word2) {
        const auto found = originals_.find(word2);
        return found == originals_.end() ? 0 : found->second;
    }

private:
    array<string, 26> code_;
    unordered_map<string, int> originals_;
};
