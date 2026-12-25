// Time: O(n)
// Space: O(1)
// Topic: String, Parsing
class Solution {
public:
    bool isNumber(string s) {
        size_t at = 0;
        const auto sign = [&] {
            if (at < s.size() && (s[at] == '+' || s[at] == '-')) ++at;
        };
        const auto digits = [&] {
            const size_t start = at;
            while (at < s.size() && s[at] >= '0' && s[at] <= '9') ++at;
            return at > start;
        };

        sign();
        bool valid = digits();
        if (at < s.size() && s[at] == '.') {
            ++at;
            // Digits on either side of the dot are enough.
            valid = digits() || valid;
        }
        if (valid && at < s.size() && (s[at] == 'e' || s[at] == 'E')) {
            ++at;
            sign();
            valid = digits();
        }
        return valid && at == s.size();
    }
};
