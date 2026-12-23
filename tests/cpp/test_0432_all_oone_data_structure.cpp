#include "test_util.h"

#include "../../C++/0432-all-oone-data-structure.cpp"

int main() {
    AllOne example;
    CHECK_EQ(example.getMaxKey(), string());
    CHECK_EQ(example.getMinKey(), string());
    example.inc("hello");
    example.inc("hello");
    CHECK_EQ(example.getMaxKey(), string("hello"));
    CHECK_EQ(example.getMinKey(), string("hello"));
    example.inc("leet");
    CHECK_EQ(example.getMaxKey(), string("hello"));
    CHECK_EQ(example.getMinKey(), string("leet"));

    for (int round = 0; round < 200; ++round) {
        AllOne actual;
        map<string, int> counts;
        for (int step = 0; step < 300; ++step) {
            const string key(1, static_cast<char>('a' + test::rand_int(0, 6)));
            if (test::rand_int(0, 1)) {
                actual.inc(key);
                ++counts[key];
            } else if (counts.count(key)) {
                actual.dec(key);
                if (--counts[key] == 0) counts.erase(key);
            }
            const string high = actual.getMaxKey(), low = actual.getMinKey();
            if (counts.empty()) {
                CHECK(high.empty() && low.empty());
                continue;
            }
            int most = 0, least = INT_MAX;
            for (const auto& [name, count] : counts) {
                most = max(most, count);
                least = min(least, count);
            }
            CHECK(counts.count(high) && counts[high] == most);
            CHECK(counts.count(low) && counts[low] == least);
        }
    }

    const double ms = test::elapsed_ms([] {
        AllOne large;
        for (int step = 0; step < 50000; ++step) {
            string key = "k";
            for (int id = step % 5000; id; id /= 26) key += static_cast<char>('a' + id % 26);
            large.inc(key);
            CHECK(!large.getMaxKey().empty());
        }
    });
    CHECK_FAST(ms, 1000);
    return test::finish("0432");
}
