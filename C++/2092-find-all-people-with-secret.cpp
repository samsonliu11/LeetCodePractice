// Time: O(m log m + n)
// Space: O(m + n)
// Topic: Graph, Union-Find, Sorting
class Solution {
public:
    vector<int> findAllPeople(int n, vector<vector<int>>& meetings, int firstPerson) {
        vector<int> order(meetings.size());
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return meetings[a][2] < meetings[b][2]; });

        vector<int> root(n);
        iota(root.begin(), root.end(), 0);
        const auto find = [&](int person) {
            while (root[person] != person) person = root[person] = root[root[person]];
            return person;
        };
        // Person 0 always stays the representative of the group that knows the secret.
        const auto unite = [&](int a, int b) {
            a = find(a);
            b = find(b);
            root[max(a, b)] = min(a, b);
        };
        unite(0, firstPerson);
        for (size_t begin = 0, end = 0; begin < order.size(); begin = end) {
            const int time = meetings[order[begin]][2];
            for (; end < order.size() && meetings[order[end]][2] == time; ++end) {
                unite(meetings[order[end]][0], meetings[order[end]][1]);
            }
            // Decide membership before resetting: links inside the batch must stay intact.
            vector<int> uninformed;
            for (size_t i = begin; i < end; ++i) {
                for (int side = 0; side < 2; ++side) {
                    const int person = meetings[order[i]][side];
                    if (find(person) != 0) uninformed.push_back(person);
                }
            }
            for (int person : uninformed) root[person] = person;
        }

        vector<int> informed;
        for (int person = 0; person < n; ++person) {
            if (find(person) == 0) informed.push_back(person);
        }
        return informed;
    }
};
