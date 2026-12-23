#include "test_util.h"

#include "../../C++/0460-lfu-cache.cpp"

struct Reference {
    struct Entry {
        int value, frequency, used;
    };
    size_t capacity;
    int clock = 0;
    map<int, Entry> entries;

    int get(int key) {
        const auto it = entries.find(key);
        if (it == entries.end()) return -1;
        ++it->second.frequency;
        it->second.used = ++clock;
        return it->second.value;
    }

    void put(int key, int value) {
        if (get(key) != -1) {
            entries[key].value = value;
            return;
        }
        if (entries.size() == capacity) {
            entries.erase(min_element(entries.begin(), entries.end(), [](const auto& a, const auto& b) {
                return tie(a.second.frequency, a.second.used) < tie(b.second.frequency, b.second.used);
            }));
        }
        entries[key] = {value, 1, ++clock};
    }
};

int main() {
    LFUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    CHECK_EQ(cache.get(1), 1);
    cache.put(3, 3);
    CHECK_EQ(cache.get(2), -1);
    CHECK_EQ(cache.get(3), 3);
    cache.put(4, 4);
    CHECK_EQ(cache.get(1), -1);
    CHECK_EQ(cache.get(3), 3);
    CHECK_EQ(cache.get(4), 4);

    for (int round = 0; round < 300; ++round) {
        const int capacity = test::rand_int(1, 6);
        LFUCache actual(capacity);
        Reference expected{static_cast<size_t>(capacity), 0, {}};
        for (int step = 0; step < 200; ++step) {
            const int key = test::rand_int(0, 9);
            if (test::rand_int(0, 1)) {
                CHECK_EQ(actual.get(key), expected.get(key));
            } else {
                const int value = test::rand_int(0, 1000000000);
                actual.put(key, value);
                expected.put(key, value);
            }
        }
    }

    const double ms = test::elapsed_ms([] {
        LFUCache large(10000);
        for (int key = 0; key < 10000; ++key) large.put(key, key);
        for (int step = 0; step < 95000; ++step) large.get(7);
        for (int step = 0; step < 95000; ++step) large.put(test::rand_int(0, 100000), step);
        CHECK_EQ(large.get(7) >= 0, true);
    });
    CHECK_FAST(ms, 1000);
    return test::finish("0460");
}
