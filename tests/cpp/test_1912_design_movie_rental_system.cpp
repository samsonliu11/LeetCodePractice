#include "test_util.h"

#include "../../C++/1912-design-movie-rental-system.cpp"

int main() {
    {
        auto init0 = 3;
        auto init1 = vector<vector<int>>({{0, 1, 5}, {0, 2, 6}, {0, 3, 7}, {1, 1, 4}, {1, 2, 7}, {2, 1, 5}});
        MovieRentingSystem object(init0, init1);
        CHECK_EQ(object.search(int(1)), (vector<int>{1, 0, 2}));
        object.rent(int(0), int(1));
        object.rent(int(1), int(2));
        CHECK_EQ(object.report(), (vector<vector<int>>{{0, 1}, {1, 2}}));
        object.drop(int(1), int(2));
        CHECK_EQ(object.search(int(2)), (vector<int>{0, 1}));
    }
    for (int round = 0; round < 60; ++round) {
        const int shops = test::rand_int(1, 7), movies = test::rand_int(1, 4);
        vector<vector<int>> entries;
        for (int s = 0; s < shops; ++s) {
            for (int m = 1; m <= movies; ++m) {
                if (test::rand_int(0, 3)) entries.push_back({s, m, test::rand_int(1, 6)});
            }
        }
        if (entries.empty()) continue;
        shuffle(entries.begin(), entries.end(), test::rng());
        MovieRentingSystem object(shops, entries);
        vector<bool> out(entries.size());
        for (int step = 0; step < 80; ++step) {
            const int i = test::rand_int(0, static_cast<int>(entries.size()) - 1);
            if (out[i]) object.drop(entries[i][0], entries[i][1]);
            else object.rent(entries[i][0], entries[i][1]);
            out[i] = !out[i];
            const int movie = test::rand_int(1, movies);
            vector<vector<int>> free, taken;
            for (size_t e = 0; e < entries.size(); ++e) {
                if (out[e]) taken.push_back({entries[e][2], entries[e][0], entries[e][1]});
                else if (entries[e][1] == movie) free.push_back({entries[e][2], entries[e][0]});
            }
            sort(free.begin(), free.end());
            sort(taken.begin(), taken.end());
            vector<int> search;
            vector<vector<int>> report;
            for (size_t e = 0; e < min<size_t>(5, free.size()); ++e) search.push_back(free[e][1]);
            for (size_t e = 0; e < min<size_t>(5, taken.size()); ++e) report.push_back({taken[e][1], taken[e][2]});
            CHECK_EQ(object.search(movie), search);
            CHECK_EQ(object.report(), report);
        }
    }
    return test::finish("1912");
}
