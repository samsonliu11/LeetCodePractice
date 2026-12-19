#include "test_util.h"
#include "../../C++/1093-statistics-from-a-large-sample.cpp"

static bool close(const vector<double>& a, const vector<double>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (fabs(a[i] - b[i]) > 1e-5) return false;
    }
    return true;
}

static vector<double> brute(const vector<int>& count) {
    vector<int> sample;
    for (int v = 0; v < 256; ++v) sample.insert(sample.end(), count[v], v);
    sort(sample.begin(), sample.end());
    const size_t n = sample.size();
    const double mean = accumulate(sample.begin(), sample.end(), 0.0) / n;
    const double median = n % 2 ? sample[n / 2] : (sample[n / 2 - 1] + sample[n / 2]) / 2.0;
    map<int, int> freq;
    for (int v : sample) ++freq[v];
    int mode = sample[0];
    for (auto [v, f] : freq) {
        if (f > freq[mode]) mode = v;
    }
    return {double(sample.front()), double(sample.back()), mean, median, double(mode)};
}

static vector<double> run(vector<int> count) { return Solution().sampleStats(count); }

static vector<int> sparse(initializer_list<pair<int, int>> items) {
    vector<int> count(256, 0);
    for (auto [v, c] : items) count[v] = c;
    return count;
}

int main() {
    CHECK(close(run(sparse({{1, 1}, {2, 3}, {3, 4}})), {1, 3, 2.375, 2.5, 3}));
    CHECK(close(run(sparse({{1, 4}, {2, 3}, {3, 2}, {4, 2}})), {1, 4, 24.0 / 11, 2, 1}));

    CHECK(close(run(sparse({{0, 1}})), {0, 0, 0, 0, 0}));
    CHECK(close(run(sparse({{255, 1}})), {255, 255, 255, 255, 255}));
    CHECK(close(run(sparse({{0, 2}, {255, 1}})), {0, 255, 85, 0, 0}));
    CHECK(close(run(sparse({{10, 1}, {20, 2}, {30, 1}})), {10, 30, 20, 20, 20}));
    CHECK(close(run(sparse({{0, 999999999}, {255, 1}})), {0, 255, 255e-9, 0, 0}));
    CHECK(close(run(sparse({{3, 500000000}, {7, 499999999}})), {3, 7, (1.5e9 + 7 * 499999999.0) / 999999999, 3, 3}));

    int checked = 0;
    while (checked < 2000) {
        vector<int> count(256, 0);
        const int distinct = test::rand_int(1, 6);
        for (int i = 0; i < distinct; ++i) count[test::rand_int(0, 255)] += test::rand_int(1, 8);
        const int top = *max_element(count.begin(), count.end());
        if (count_if(count.begin(), count.end(), [&](int c) { return c == top; }) > 1) continue;
        ++checked;
        CHECK(close(run(count), brute(count)));
    }

    vector<int> big(256);
    for (int& c : big) c = test::rand_int(0, 3000000);
    big[17] = 1000000000 - accumulate(big.begin(), big.end(), 0LL) + big[17];
    vector<double> out;
    const double ms = test::elapsed_ms([&] {
        for (int rep = 0; rep < 100000; ++rep) out = run(big);
    });
    CHECK_EQ(static_cast<int>(out[4]), 17);
    CHECK_FAST(ms, 2000.0);

    return test::finish("1093");
}
