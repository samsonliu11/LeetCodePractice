// Time: O(n log n)
// Space: O(n)
// Topic: Stack, Expression Parsing
class Solution {
public:
    int evaluate(string expression) {
        text_ = std::move(expression);
        at_ = 0;
        scopes_.clear();
        return parse();
    }

private:
    string text_;
    size_t at_ = 0;
    // The innermost binding of each variable is at the back of its stack.
    map<string, vector<int>> scopes_;

    string word() {
        const size_t begin = at_;
        while (at_ < text_.size() && text_[at_] != ' ' && text_[at_] != ')') ++at_;
        return text_.substr(begin, at_ - begin);
    }

    int parse() {
        if (text_[at_] != '(') {
            const string token = word();
            return islower(static_cast<unsigned char>(token[0])) ? scopes_[token].back() : stoi(token);
        }
        ++at_;
        const string keyword = word();
        ++at_;
        int value = 0;
        if (keyword == "let") {
            value = parseLet();
        } else {
            const int left = parse();
            ++at_;
            const int right = parse();
            value = keyword == "add" ? left + right : left * right;
        }
        ++at_;
        return value;
    }

    int parseLet() {
        vector<string> bound;
        while (islower(static_cast<unsigned char>(text_[at_]))) {
            const size_t begin = at_;
            const string name = word();
            // A name directly followed by ')' is the result expression, not a binding.
            if (text_[at_] == ')') {
                at_ = begin;
                break;
            }
            ++at_;
            const int value = parse();
            ++at_;
            scopes_[name].push_back(value);
            bound.push_back(name);
        }
        const int result = parse();
        for (const string& name : bound) scopes_[name].pop_back();
        return result;
    }
};
