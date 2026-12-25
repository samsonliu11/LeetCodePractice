// Time: O(log v) per call for value range v
// Space: O(m + v)
// Topic: Fenwick Tree, Design, Sliding Window
class MKAverage {
public:
    MKAverage(int m, int k) : m_(m), k_(k), count_(kSize + 1), sum_(kSize + 1) {}

    void addElement(int num) {
        window_.push(num);
        update(num, 1);
        if (static_cast<int>(window_.size()) > m_) {
            update(window_.front(), -1);
            window_.pop();
        }
    }

    int calculateMKAverage() {
        if (static_cast<int>(window_.size()) < m_) return -1;
        return static_cast<int>((smallest(m_ - k_) - smallest(k_)) / (m_ - 2 * k_));
    }

private:
    static constexpr int kSize = 1 << 17;  // power of two above the largest value

    void update(int num, int delta) {
        for (int i = num; i <= kSize; i += i & -i) {
            count_[i] += delta;
            sum_[i] += static_cast<long long>(delta) * num;
        }
    }

    // Sum of the `rank` smallest elements in the window.
    long long smallest(int rank) const {
        int value = 0;
        long long total = 0;
        for (int step = kSize / 2; step > 0; step /= 2) {
            if (count_[value + step] < rank) {
                value += step;
                rank -= count_[value];
                total += sum_[value];
            }
        }
        // Everything still missing are copies of the next value.
        return total + static_cast<long long>(rank) * (value + 1);
    }

    int m_, k_;
    vector<int> count_;
    vector<long long> sum_;
    queue<int> window_;
};
