#include "test_util.h"

#include "../../C++/0332-reconstruct-itinerary.cpp"

static bool extend(const vector<vector<string>>& sorted, vector<bool>& used, vector<string>& route) {
    if (route.size() == sorted.size() + 1) return true;
    for (size_t i = 0; i < sorted.size(); ++i) {
        if (used[i] || sorted[i][0] != route.back()) continue;
        used[i] = true;
        route.push_back(sorted[i][1]);
        if (extend(sorted, used, route)) return true;
        route.pop_back();
        used[i] = false;
    }
    return false;
}

// Backtracking in lexical order: the first complete itinerary is the smallest.
static vector<string> brute(vector<vector<string>> tickets) {
    sort(tickets.begin(), tickets.end());
    vector<bool> used(tickets.size());
    vector<string> route{"JFK"};
    extend(tickets, used, route);
    return route;
}

static vector<vector<string>> random_trip(int flights, int airports) {
    vector<string> names{"JFK"};
    for (int i = 1; i < airports; ++i) names.push_back(string("A") + char('A' + i / 26) + char('A' + i % 26));
    vector<vector<string>> tickets;
    for (int at = 0; flights > 0; --flights) {
        const int to = (at + test::rand_int(1, airports - 1)) % airports;
        tickets.push_back({names[at], names[to]});
        at = to;
    }
    shuffle(tickets.begin(), tickets.end(), test::rng());
    return tickets;
}

int main() {
    const auto solve = [](vector<vector<string>> tickets) {
        return Solution().findItinerary(tickets);
    };
    CHECK_EQ(solve({{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}}),
             (vector<string>{"JFK", "MUC", "LHR", "SFO", "SJC"}));
    CHECK_EQ(solve({{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}}),
             (vector<string>{"JFK", "ATL", "JFK", "SFO", "ATL", "SFO"}));
    CHECK_EQ(solve({{"JFK", "KUL"}, {"JFK", "NRT"}, {"NRT", "JFK"}}),
             (vector<string>{"JFK", "NRT", "JFK", "KUL"}));
    for (int round = 0; round < 1500; ++round) {
        const auto tickets = random_trip(test::rand_int(1, 10), test::rand_int(2, 5));
        CHECK_EQ(solve(tickets), brute(tickets));
    }
    for (int airports : {2, 20, 300}) {
        CHECK_EQ(solve(random_trip(300, airports)).size(), size_t{301});
    }
    return test::finish("0332");
}
