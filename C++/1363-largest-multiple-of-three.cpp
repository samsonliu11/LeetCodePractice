// Time: O(n)
// Space: O(n)
// Topic: Greedy, Counting, Math
class Solution {
public:
    string largestMultipleOfThree(vector<int>& digits) {
        array<int, 10> count{};
        int remainder = 0;
        for (int digit : digits) {
            ++count[digit];
            remainder = (remainder + digit) % 3;
        }
        // Drops up to `amount` of the smallest digits of one residue class.
        const auto drop = [&](int residue, int amount) {
            for (int digit = residue; digit < 10; digit += 3) {
                const int dropped = min(amount, count[digit]);
                count[digit] -= dropped;
                amount -= dropped;
            }
        };
        // Lose one digit if possible, and otherwise two of the opposite residue.
        if (remainder != 0) {
            const int same = count[remainder] + count[remainder + 3] + count[remainder + 6];
            if (same > 0) {
                drop(remainder, 1);
            } else {
                drop(3 - remainder, 2);
            }
        }
        string number;
        for (int digit = 9; digit >= 0; --digit) {
            number.append(count[digit], static_cast<char>('0' + digit));
        }
        // Only zeros left: a single one is the whole number.
        if (!number.empty() && number[0] == '0') return "0";
        return number;
    }
};
