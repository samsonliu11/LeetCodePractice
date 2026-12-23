#include "test_util.h"

#include "../../C++/0146-lru-cache.cpp"

struct Reference {
    size_t capacity;
    vector<pair<int, int>> entries;  // Most recent last.

    int get(int key) {
        for (size_t i = 0; i < entries.size(); ++i) {
            if (entries[i].first != key) continue;
            const pair<int, int> entry = entries[i];
            entries.erase(entries.begin() + i);
            entries.push_back(entry);
            return entry.second;
        }
        return -1;
    }

    void put(int key, int value) {
        if (get(key) != -1) {
            entries.back().second = value;
            return;
        }
        if (entries.size() == capacity) entries.erase(entries.begin());
        entries.emplace_back(key, value);
    }
};

int main() {
    LRUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    CHECK_EQ(cache.get(1), 1);
    cache.put(3, 3);
    CHECK_EQ(cache.get(2), -1);
    cache.put(4, 4);
    CHECK_EQ(cache.get(1), -1);
    CHECK_EQ(cache.get(3), 3);
    CHECK_EQ(cache.get(4), 4);

    for (int round = 0; round < 200; ++round) {
        const int capacity = test::rand_int(1, 6);
        LRUCache actual(capacity);
        Reference expected{static_cast<size_t>(capacity), {}};
        for (int step = 0; step < 200; ++step) {
            const int key = test::rand_int(0, 9);
            if (test::rand_int(0, 1)) {
                CHECK_EQ(actual.get(key), expected.get(key));
            } else {
                const int value = test::rand_int(0, 100000);
                actual.put(key, value);
                expected.put(key, value);
            }
        }
    }

    const double ms = test::elapsed_ms([] {
        LRUCache large(3000);
        long long hits = 0;
        for (int step = 0; step < 200000; ++step) {
            if (step % 2) hits += large.get(test::rand_int(0, 10000)) >= 0;
            else large.put(test::rand_int(0, 10000), step % 100001);
        }
        CHECK(hits > 0);
    });
    CHECK_FAST(ms, 1000);
    return test::finish("0146");
}
