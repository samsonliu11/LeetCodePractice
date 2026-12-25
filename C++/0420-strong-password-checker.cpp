// Time: O(n)
// Space: O(n)
// Topic: Greedy, String
class Solution {
public:
    int strongPasswordChecker(string password) {
        const int n = password.size();
        bool lower = false, upper = false, digit = false;
        for (unsigned char c : password) {
            lower = lower || islower(c);
            upper = upper || isupper(c);
            digit = digit || isdigit(c);
        }
        const int missing = 3 - lower - upper - digit;
        // One insertion both splits a run and supplies a missing kind.
        if (n < 6) return max(missing, 6 - n);

        // A run of length r needs r / 3 replacements. Deleting r % 3 + 1 letters saves the first
        // of them, and every further saving in that run costs three deletions.
        int replacements = 0;
        array<int, 3> runs{};
        for (int i = 0, end = 0; i < n; i = end) {
            while (end < n && password[end] == password[i]) ++end;
            if (end - i < 3) continue;
            replacements += (end - i) / 3;
            ++runs[(end - i) % 3];
        }
        const int deletions = max(0, n - 20);
        int spare = deletions;
        for (int price : {1, 2}) {
            const int saved = min(runs[price - 1], spare / price);
            replacements -= saved;
            spare -= saved * price;
        }
        replacements = max(0, replacements - spare / 3);
        return deletions + max(missing, replacements);
    }
};
