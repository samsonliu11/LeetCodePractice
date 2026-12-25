#include "test_util.h"

#include "../../C++/1106-parsing-a-boolean-expression.cpp"

static pair<string, bool> generate(int depth) {
    const int kind = depth == 0 ? 0 : test::rand_int(0, 3);
    if (kind == 0) {
        const bool value = test::rand_int(0, 1);
        return {value ? "t" : "f", value};
    }
    if (kind == 1) {
        const auto [text, value] = generate(depth - 1);
        return {"!(" + text + ")", !value};
    }
    string text = kind == 2 ? "&(" : "|(";
    bool all = true, any = false;
    for (int i = test::rand_int(1, 4); i > 0; --i) {
        const auto [part, value] = generate(depth - 1);
        text += part + (i > 1 ? "," : ")");
        all = all && value;
        any = any || value;
    }
    return {text, kind == 2 ? all : any};
}

int main() {
    const auto solve = [](string expression) { return Solution().parseBoolExpr(expression); };
    CHECK_EQ(solve("&(|(f))"), false);
    CHECK_EQ(solve("|(f,f,f,t)"), true);
    CHECK_EQ(solve("!(&(f,t))"), true);
    for (int round = 0; round < 5000; ++round) {
        const auto [text, value] = generate(test::rand_int(0, 5));
        CHECK_EQ(solve(text), value);
    }
    string deep;
    for (int i = 0; i < 6666; ++i) deep += "!(";
    CHECK_EQ(solve(deep + "t" + string(6666, ')')), true);
    return test::finish("1106");
}
