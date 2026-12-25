#include "test_util.h"

#include "../../C++/0770-basic-calculator-iv.cpp"

// Builds a random expression together with its value under a fixed assignment.
struct Generated {
    string text;
    long long value;
};

static const map<string, long long> kValues{{"a", 3}, {"b", -7}, {"ab", 11}, {"c", 5}};

static Generated generate(int depth, bool factor) {
    const int kind = depth == 0 ? 0 : test::rand_int(0, 3);
    if (kind == 0) {
        if (test::rand_int(0, 2) == 0) {
            const int number = test::rand_int(0, 9);
            return {to_string(number), number};
        }
        const auto pick = next(kValues.begin(), test::rand_int(0, 3));
        return {pick->first, pick->second};
    }
    if (kind == 1) {
        const auto a = generate(depth - 1, true), b = generate(depth - 1, true);
        // The right operand of a product may itself be a product without parentheses.
        return {a.text + " * " + b.text, a.value * b.value};
    }
    const auto a = generate(depth - 1, false), b = generate(depth - 1, true);
    const bool plus = kind == 2;
    const string text = a.text + (plus ? " + " : " - ") + b.text;
    const long long value = plus ? a.value + b.value : a.value - b.value;
    return {factor ? "(" + text + ")" : text, value};
}

static bool well_formed(const vector<string>& tokens, long long expected) {
    vector<vector<string>> terms;
    long long value = 0;
    for (const string& token : tokens) {
        stringstream stream(token);
        string part;
        getline(stream, part, '*');
        long long product = stoll(part);
        if (product == 0) return false;
        terms.emplace_back();
        while (getline(stream, part, '*')) {
            terms.back().push_back(part);
            product *= kValues.at(part);
        }
        if (!is_sorted(terms.back().begin(), terms.back().end())) return false;
        value += product;
    }
    for (size_t i = 1; i < terms.size(); ++i) {
        const auto &a = terms[i - 1], &b = terms[i];
        if (a.size() < b.size() || (a.size() == b.size() && a >= b)) return false;
    }
    return value == expected;
}

int main() {
    const auto solve = [](string expression, vector<string> evalvars, vector<int> evalints) {
        return Solution().basicCalculatorIV(expression, evalvars, evalints);
    };
    CHECK_EQ(solve("e + 8 - a + 5", {"e"}, {1}), (vector<string>{"-1*a", "14"}));
    CHECK_EQ(solve("e - 8 + temperature - pressure", {"e", "temperature"}, {1, 12}),
             (vector<string>{"-1*pressure", "5"}));
    CHECK_EQ(solve("(e + 8) * (e - 8)", {}, {}), (vector<string>{"1*e*e", "-64"}));
    CHECK_EQ(solve("0", {}, {}), vector<string>{});
    CHECK_EQ(solve("((a - b) * (b - c) + (c - a)) * ((a - b) + (b - c) * (c - a))", {}, {}).size(),
             size_t{22});
    for (int round = 0; round < 3000; ++round) {
        const auto [text, value] = generate(test::rand_int(0, 4), false);
        CHECK(well_formed(solve(text, {}, {}), value));
        CHECK_EQ(solve(text, {"a", "b", "ab", "c"}, {3, -7, 11, 5}),
                 value ? vector<string>{to_string(value)} : vector<string>{});
    }
    return test::finish("0770");
}
