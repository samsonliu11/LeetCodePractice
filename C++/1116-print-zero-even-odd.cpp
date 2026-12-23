// Time: O(n) per thread
// Space: O(1)
// Topic: Concurrency, Condition Variable
class ZeroEvenOdd {
public:
    ZeroEvenOdd(int n) : n_(n) {}

    void zero(function<void(int)> printNumber) {
        for (int i = 1; i <= n_; ++i) {
            unique_lock<mutex> lock(mutex_);
            stateChanged_.wait(lock, [&] { return zeroTurn_; });
            printNumber(0);
            zeroTurn_ = false;
            stateChanged_.notify_all();
        }
    }

    void even(function<void(int)> printNumber) { printFrom(2, printNumber); }
    void odd(function<void(int)> printNumber) { printFrom(1, printNumber); }

private:
    void printFrom(int first, const function<void(int)>& printNumber) {
        for (int i = first; i <= n_; i += 2) {
            unique_lock<mutex> lock(mutex_);
            stateChanged_.wait(lock, [&] { return !zeroTurn_ && next_ == i; });
            printNumber(i);
            ++next_;
            zeroTurn_ = true;
            stateChanged_.notify_all();
        }
    }

    const int n_;
    mutex mutex_;
    condition_variable stateChanged_;
    bool zeroTurn_ = true;
    int next_ = 1;
};
