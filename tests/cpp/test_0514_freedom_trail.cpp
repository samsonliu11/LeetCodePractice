#include "test_util.h"

#include "../../C++/0514-freedom-trail.cpp"

// Breadth-first search over (ring position, letters spelled), one action at a time.
static int brute(const string& ring, const string& key) {
    const int size = ring.size();
    set<pair<int, size_t>> seen{{0, 0}};
    vector<pair<int, size_t>> layer{{0, 0}};
    for (int steps = 0;; ++steps) {
        vector<pair<int, size_t>> next;
        for (const auto& [at, done] : layer) {
            if (done == key.size()) return steps;
            for (const auto& to : {pair{(at + 1) % size, done}, {(at + size - 1) % size, done},
                                   {at, done + (ring[at] == key[done])}}) {
                if (seen.insert(to).second) next.push_back(to);
            }
        }
        layer.swap(next);
    }
}

int main() {
    const auto solve = [](string ring, string key) {
        return Solution().findRotateSteps(ring, key);
    };
    CHECK_EQ(solve("godding", "gd"), 4);
    CHECK_EQ(solve("godding", "godding"), 13);
    for (int round = 0; round < 1500; ++round) {
        const auto ring = test::rand_string(test::rand_int(1, 10), "abc");
        const auto key = test::rand_string(test::rand_int(1, 6), ring);
        CHECK_EQ(solve(ring, key), brute(ring, key));
    }
    CHECK_FAST(test::elapsed_ms([&] { CHECK_EQ(solve(string(100, 'a'), string(100, 'a')), 100); }), 50);
    return test::finish("0514");
}
