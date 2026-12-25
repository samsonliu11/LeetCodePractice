#include "test_util.h"

#include "../../C++/1825-finding-mk-average.cpp"

static int brute(const vector<int>& stream, int m, int k) {
    if (static_cast<int>(stream.size()) < m) return -1;
    vector<int> tail(stream.end() - m, stream.end());
    sort(tail.begin(), tail.end());
    return static_cast<int>(accumulate(tail.begin() + k, tail.end() - k, 0LL) / (m - 2 * k));
}

int main() {
    {
        MKAverage average(3, 1);
        average.addElement(3);
        average.addElement(1);
        CHECK_EQ(average.calculateMKAverage(), -1);
        average.addElement(10);
        CHECK_EQ(average.calculateMKAverage(), 3);
        for (int i = 0; i < 3; ++i) average.addElement(5);
        CHECK_EQ(average.calculateMKAverage(), 5);
    }
    for (int round = 0; round < 60; ++round) {
        const int m = test::rand_int(3, 9), k = test::rand_int(1, (m - 1) / 2);
        const int top = round % 2 ? 6 : 100000;
        MKAverage average(m, k);
        vector<int> stream;
        for (int step = 0; step < 60; ++step) {
            stream.push_back(test::rand_int(1, top));
            average.addElement(stream.back());
            CHECK_EQ(average.calculateMKAverage(), brute(stream, m, k));
        }
    }
    CHECK_FAST(test::elapsed_ms([&] {
        MKAverage average(49999, 1);
        for (int i = 0; i < 50000; ++i) {
            average.addElement(100000);
            CHECK_EQ(average.calculateMKAverage(), i < 49998 ? -1 : 100000);
        }
    }), 200);
    return test::finish("1825");
}
