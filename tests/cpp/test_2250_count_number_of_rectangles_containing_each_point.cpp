#include "test_util.h"
#include "../../C++/2250-count-number-of-rectangles-containing-each-point.cpp"

static vector<int> brute(const vector<vector<int>>& rects, const vector<vector<int>>& pts) {
    vector<int> out;
    for (const auto& p : pts) {
        int c = 0;
        for (const auto& r : rects) c += p[0] <= r[0] && p[1] <= r[1];
        out.push_back(c);
    }
    return out;
}

static vector<vector<int>> unique_pairs(int count, int maxx, int maxy) {
    set<pair<int, int>> seen;
    while (static_cast<int>(seen.size()) < count) seen.insert({test::rand_int(1, maxx), test::rand_int(1, maxy)});
    vector<vector<int>> out;
    for (auto [x, y] : seen) out.push_back({x, y});
    shuffle(out.begin(), out.end(), test::rng());
    return out;
}

static vector<int> run(vector<vector<int>> rects, vector<vector<int>> pts) {
    return Solution().countRectangles(rects, pts);
}

int main() {
    CHECK_EQ(run({{1, 2}, {2, 3}, {2, 5}}, {{2, 1}, {1, 4}}), vector<int>({2, 1}));
    CHECK_EQ(run({{1, 1}, {2, 2}, {3, 3}}, {{1, 3}, {1, 1}}), vector<int>({1, 3}));

    CHECK_EQ(run({{1, 1}}, {{1, 1}}), vector<int>({1}));
    CHECK_EQ(run({{1, 1}}, {{2, 1}, {1, 2}}), vector<int>({0, 0}));
    CHECK_EQ(run({{1000000000, 100}, {5, 100}}, {{1000000000, 100}, {6, 1}, {1, 1}}), vector<int>({1, 1, 2}));

    for (int iter = 0; iter < 2000; ++iter) {
        const int span = iter % 2 ? 5 : 1000000000;
        const int hspan = iter % 3 ? 4 : 100;
        const auto rects = unique_pairs(test::rand_int(1, static_cast<int>(min(15LL, 1LL * span * hspan))), span, hspan);
        const auto pts = unique_pairs(test::rand_int(1, static_cast<int>(min(15LL, 1LL * span * hspan))), span, hspan);
        CHECK_EQ(run(rects, pts), brute(rects, pts));
    }

    const auto rects = unique_pairs(50000, 1000000000, 100);
    vector<vector<int>> pts = unique_pairs(50000, 1000000000, 100);
    for (int i = 0; i < 1000; ++i) pts[i] = {i + 1, 1};
    vector<int> out;
    const double ms = test::elapsed_ms([&] { out = run(rects, pts); });
    CHECK_EQ(out[0], 50000);
    CHECK_FAST(ms, 1500.0);

    return test::finish("2250");
}
