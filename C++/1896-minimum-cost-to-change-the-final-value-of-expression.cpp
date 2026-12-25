// Time: O(n)
// Space: O(n)
// Topic: Stack, Dynamic Programming, Parsing, String
class Solution {
public:
    int minOperationsToFlip(string expression) {
        // Value of a subexpression and the cost of flipping it.
        struct Part {
            bool value;
            int cost;
        };
        const auto combine = [](Part a, char op, Part b) {
            const bool value = op == '&' ? a.value && b.value : a.value || b.value;
            // Switching the operator is enough when the operands differ.
            if (a.value != b.value) return Part{value, 1};
            // "1&1" and "0|0" flip with one operand; "0&0" and "1|1" also need the other operator.
            const bool decided = a.value == (op == '&');
            return Part{value, min(a.cost, b.cost) + !decided};
        };
        // Pending operators ('(' marks an open group) and the operands to their left.
        vector<Part> parts;
        vector<char> marks;
        const auto push = [&](Part part) {
            if (!marks.empty() && marks.back() != '(') {
                part = combine(parts.back(), marks.back(), part);
                parts.pop_back();
                marks.pop_back();
            }
            parts.push_back(part);
        };
        for (const char c : expression) {
            if (c == '0' || c == '1') {
                push({c == '1', 1});
            } else if (c == ')') {
                const Part group = parts.back();
                parts.pop_back();
                marks.pop_back();
                push(group);
            } else {
                marks.push_back(c);
            }
        }
        return parts.back().cost;
    }
};
