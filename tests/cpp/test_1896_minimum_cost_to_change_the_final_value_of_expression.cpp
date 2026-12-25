#include "test_util.h"

#include "../../C++/1896-minimum-cost-to-change-the-final-value-of-expression.cpp"

static int solve(string expression) {
    return Solution().minOperationsToFlip(expression);
}

static bool evaluate(const string& text, size_t& at) {
    bool value = false;
    for (char op = '|'; at < text.size() && text[at] != ')';) {
        bool operand;
        if (text[at] == '(') {
            ++at;
            operand = evaluate(text, at);
        } else {
            operand = text[at] == '1';
        }
        ++at;
        value = op == '|' ? value || operand : value && operand;
        if (at < text.size() && text[at] != ')') op = text[at++];
    }
    return value;
}

static string build(int depth) {
    string text;
    for (int terms = test::rand_int(1, 3); terms > 0; --terms) {
        text += depth && test::rand_int(0, 1) ? "(" + build(depth - 1) + ")" : test::rand_string(1, "01");
        if (terms > 1) text += test::rand_string(1, "&|");
    }
    return text;
}

int main() {
    CHECK_EQ(solve("1&(0|1)"), 1);
    CHECK_EQ(solve("(0&0)&(0&0&0)"), 3);
    CHECK_EQ(solve("(0|(1|0&1))"), 1);
    int tested = 0;
    while (tested < 400) {
        const string text = build(2);
        vector<size_t> spots;
        for (size_t i = 0; i < text.size(); ++i) {
            if (text[i] != '(' && text[i] != ')') spots.push_back(i);
        }
        if (spots.size() > 11) continue;
        ++tested;
        size_t at = 0;
        const bool original = evaluate(text, at);
        int best = INT_MAX;
        for (int mask = 1; mask < 1 << spots.size(); ++mask) {
            string other = text;
            for (size_t i = 0; i < spots.size(); ++i) {
                if (!(mask >> i & 1)) continue;
                char& c = other[spots[i]];
                c = c == '0' ? '1' : c == '1' ? '0' : c == '&' ? '|' : '&';
            }
            at = 0;
            if (evaluate(other, at) != original) best = min(best, static_cast<int>(bitset<32>(mask).count()));
        }
        CHECK_EQ(solve(text), best);
    }
    CHECK_EQ(solve(string(49999, '(') + "1" + string(49999, ')')), 1);
    return test::finish("1896");
}
