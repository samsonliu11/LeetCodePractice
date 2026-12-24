#include "test_util.h"

#include "../../C++/0736-parse-lisp-expression.cpp"

struct Generated {
    string text;
    long long value;
};

// Builds an expression together with its value under an explicit environment copy.
static Generated generate(int depth, map<string, long long> scope) {
    const int kind = depth == 0 ? 0 : test::rand_int(0, 3);
    if (kind == 0) {
        if (!scope.empty() && test::rand_int(0, 1)) {
            auto it = scope.begin();
            advance(it, test::rand_int(0, scope.size() - 1));
            return {it->first, it->second};
        }
        const int number = test::rand_int(-9, 9);
        return {to_string(number), number};
    }
    if (kind == 1) {
        static const vector<string> names{"a", "b", "x1", "adder", "letter", "m"};
        string text = "(let";
        for (int i = test::rand_int(1, 3); i > 0; --i) {
            const string name = names[test::rand_int(0, names.size() - 1)];
            const auto bound = generate(depth - 1, scope);
            text += " " + name + " " + bound.text;
            scope[name] = bound.value;
        }
        const auto result = generate(depth - 1, scope);
        return {text + " " + result.text + ")", result.value};
    }
    const auto left = generate(depth - 1, scope), right = generate(depth - 1, scope);
    return {string(kind == 2 ? "(add " : "(mult ") + left.text + " " + right.text + ")",
            kind == 2 ? left.value + right.value : left.value * right.value};
}

int main() {
    const auto solve = [](const string& expression) { return Solution().evaluate(expression); };
    CHECK_EQ(solve("(let x 2 (mult x (let x 3 y 4 (add x y))))"), 14);
    CHECK_EQ(solve("(let x 3 x 2 x)"), 2);
    CHECK_EQ(solve("(let x 1 y 2 x (add x y) (add x y))"), 5);
    CHECK_EQ(solve("-7"), -7);
    CHECK_EQ(solve("(let x 7 -12)"), -12);
    CHECK_EQ(solve("(let x 2 (add (let x 3 (let x 4 x)) x))"), 6);
    for (int round = 0; round < 5000; ++round) {
        const auto sample = generate(test::rand_int(0, 3), {});
        if (sample.text.size() <= 2000 && abs(sample.value) < 40000) CHECK_EQ(solve(sample.text), static_cast<int>(sample.value));
    }
    string nested = "1";
    while (nested.size() < 1990) nested = "(add 1 " + nested + ")";
    CHECK_EQ(solve(nested), static_cast<int>(nested.size() / 8) + 1);
    return test::finish("0736");
}
