// Time: O(e log e) for e tickets
// Space: O(e)
// Topic: Graph, Eulerian Path
class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        vector<vector<string>> ordered(tickets);
        sort(ordered.rbegin(), ordered.rend());
        // Destinations are stored in descending order, so the back is the smallest unused one.
        unordered_map<string, vector<string>> flights;
        for (const auto& ticket : ordered) flights[ticket[0]].push_back(ticket[1]);

        vector<string> route, stack{"JFK"};
        while (!stack.empty()) {
            vector<string>& next = flights[stack.back()];
            if (next.empty()) {
                // A stuck airport has no unused flights left, so it ends the remaining trail.
                route.push_back(stack.back());
                stack.pop_back();
            } else {
                const string to = next.back();
                next.pop_back();
                stack.push_back(to);
            }
        }
        reverse(route.begin(), route.end());
        return route;
    }
};
