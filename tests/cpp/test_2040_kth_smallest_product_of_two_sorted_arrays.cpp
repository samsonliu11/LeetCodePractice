#include "test_util.h"

#include "../../C++/2040-kth-smallest-product-of-two-sorted-arrays.cpp"

int main() {
    const auto solve = [](vector<int> a, vector<int> b, long long k) { return Solution().kthSmallestProduct(a, b, k); };
    CHECK_EQ(solve({2, 5}, {3, 4}, 2), 8LL);
    CHECK_EQ(solve({-4, -2, 0, 3}, {2, 4}, 6), 0LL);
    CHECK_EQ(solve({-2, -1, 0, 1, 2}, {-3, -1, 2, 4, 5}, 3), -6LL);
    CHECK_EQ(solve({-100000}, {100000}, 1), -10000000000LL);
    CHECK_EQ(solve({0, 0}, {-5, 5}, 4), 0LL);
    for (int round = 0; round < 800; ++round) {
        const int limit = round % 2 ? 4 : 100000, shift = test::rand_int(-1, 1) * limit;
        auto a = test::rand_ints(test::rand_int(1, 8), max(-100000, shift - limit), min(100000, shift + limit));
        auto b = test::rand_ints(test::rand_int(1, 8), -limit, limit);
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        vector<long long> products;
        for (int x : a)
            for (int y : b) products.push_back(static_cast<long long>(x) * y);
        sort(products.begin(), products.end());
        for (size_t k = 1; k <= products.size(); ++k) CHECK_EQ(solve(a, b, k), products[k - 1]);
    }
    auto a = test::rand_ints(50000, -100000, 100000), b = test::rand_ints(50000, -100000, 100000);
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    CHECK_FAST(test::elapsed_ms([&] {
        for (long long k : {1LL, 1250000000LL, 2500000000LL}) solve(a, b, k);
    }), 100);
    return test::finish("2040");
}
