// Time: O(n + t * d * log t) for t generated terms of degree up to d
// Space: O(n + t * d)
// Topic: String, Parsing, Hash Table
class Solution {
public:
    vector<string> basicCalculatorIV(string expression, vector<string>& evalvars,
                                     vector<int>& evalints) {
        values_.clear();
        for (size_t i = 0; i < evalvars.size(); ++i) values_[evalvars[i]] = evalints[i];
        text_ = expression;
        at_ = 0;

        const Polynomial result = sum();
        vector<const Polynomial::value_type*> terms;
        for (const auto& term : result) {
            if (term.second != 0) terms.push_back(&term);
        }
        // The map is already in lexicographic order; a stable sort only groups the degrees.
        stable_sort(terms.begin(), terms.end(), [](const auto* a, const auto* b) {
            return a->first.size() > b->first.size();
        });
        vector<string> tokens;
        for (const auto* term : terms) {
            string token = to_string(term->second);
            for (const string& variable : term->first) token += "*" + variable;
            tokens.push_back(token);
        }
        return tokens;
    }

private:
    // Coefficients by sorted variable list; the empty list is the constant term.
    using Polynomial = map<vector<string>, long long>;

    char peek() {
        while (at_ < text_.size() && text_[at_] == ' ') ++at_;
        return at_ < text_.size() ? text_[at_] : '\0';
    }

    Polynomial sum() {
        Polynomial total = product();
        while (peek() == '+' || peek() == '-') {
            const int sign = text_[at_++] == '+' ? 1 : -1;
            for (const auto& [variables, factor] : product()) total[variables] += sign * factor;
        }
        return total;
    }

    Polynomial product() {
        Polynomial total = atom();
        while (peek() == '*') {
            ++at_;
            const Polynomial right = atom();
            Polynomial next;
            for (const auto& [a, x] : total) {
                for (const auto& [b, y] : right) {
                    vector<string> variables;
                    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(variables));
                    next[variables] += x * y;
                }
            }
            total.swap(next);
        }
        return total;
    }

    Polynomial atom() {
        if (peek() == '(') {
            ++at_;
            Polynomial inner = sum();
            peek();
            ++at_;
            return inner;
        }
        const size_t start = at_;
        while (at_ < text_.size() && isalnum(static_cast<unsigned char>(text_[at_]))) ++at_;
        const string token = text_.substr(start, at_ - start);
        if (isdigit(static_cast<unsigned char>(token[0]))) return {{{}, stoll(token)}};
        const auto known = values_.find(token);
        if (known != values_.end()) return {{{}, known->second}};
        return {{{token}, 1}};
    }

    unordered_map<string, int> values_;
    string text_;
    size_t at_ = 0;
};
