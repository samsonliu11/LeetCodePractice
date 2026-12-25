#include "test_util.h"

#include "../../C++/1687-delivering-boxes-from-storage-to-ports.cpp"

static int brute(const vector<vector<int>>& boxes, int max_boxes, int max_weight) {
    const int n = boxes.size();
    vector<int> best(n + 1, INT_MAX);
    best[0] = 0;
    for (int from = 0; from < n; ++from) {
        long long weight = 0;
        int trips = 1, at = 0;
        for (int to = from; to < n && to - from < max_boxes; ++to) {
            weight += boxes[to][1];
            if (weight > max_weight) break;
            trips += boxes[to][0] != at;
            at = boxes[to][0];
            best[to + 1] = min(best[to + 1], best[from] + trips);
        }
    }
    return best[n];
}

static vector<vector<int>> random_boxes(int n, int ports, int weight) {
    vector<vector<int>> boxes(n);
    for (auto& box : boxes) box = {test::rand_int(1, ports), test::rand_int(1, weight)};
    return boxes;
}

int main() {
    const auto solve = [](vector<vector<int>> boxes, int portsCount, int maxBoxes, int maxWeight) {
        return Solution().boxDelivering(boxes, portsCount, maxBoxes, maxWeight);
    };
    CHECK_EQ(solve({{1, 1}, {2, 1}, {1, 1}}, 2, 3, 3), 4);
    CHECK_EQ(solve({{1, 2}, {3, 3}, {3, 1}, {3, 1}, {2, 4}}, 3, 3, 6), 6);
    CHECK_EQ(solve({{1, 4}, {1, 2}, {2, 1}, {2, 1}, {3, 2}, {3, 4}}, 3, 6, 7), 6);
    for (int round = 0; round < 3000; ++round) {
        const int ports = test::rand_int(1, 4), weight = test::rand_int(1, 12), load = test::rand_int(1, 6);
        const auto boxes = random_boxes(test::rand_int(1, 14), ports, min(weight, 5));
        CHECK_EQ(solve(boxes, ports, load, weight), brute(boxes, load, weight));
    }
    const auto boxes = random_boxes(100000, 3, 100);
    CHECK_FAST(test::elapsed_ms([&] {
        CHECK_EQ(solve(boxes, 3, 500, 20000), brute(boxes, 500, 20000));
    }), 1500);
    return test::finish("1687");
}
