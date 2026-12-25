// Time: O(n)
// Space: O(n)
// Topic: Stack, Parsing, String
class Solution {
public:
    bool parseBoolExpr(string expression) {
        string stack;
        for (char symbol : expression) {
            if (symbol == ',' || symbol == '(') continue;
            if (symbol != ')') {
                stack += symbol;
                continue;
            }
            // The operands of the innermost open operator lie on top of it.
            bool any_true = false, any_false = false;
            for (; stack.back() == 't' || stack.back() == 'f'; stack.pop_back()) {
                (stack.back() == 't' ? any_true : any_false) = true;
            }
            const char op = stack.back();
            const bool value = op == '|' ? any_true : !any_false;
            stack.back() = (op == '!' ? any_false : value) ? 't' : 'f';
        }
        return stack == "t";
    }
};
