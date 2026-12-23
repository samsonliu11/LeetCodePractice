// Time: O(n) per thread
// Space: O(1)
// Topic: Concurrency, Condition Variable
class FooBar {
public:
    FooBar(int n) : n_(n) {}

    void foo(function<void()> printFoo) { run(true, printFoo); }
    void bar(function<void()> printBar) { run(false, printBar); }

private:
    void run(bool isFoo, const function<void()>& print) {
        for (int i = 0; i < n_; ++i) {
            unique_lock<mutex> lock(mutex_);
            turnChanged_.wait(lock, [&] { return fooTurn_ == isFoo; });
            print();
            fooTurn_ = !isFoo;
            turnChanged_.notify_one();
        }
    }

    const int n_;
    mutex mutex_;
    condition_variable turnChanged_;
    bool fooTurn_ = true;
};
