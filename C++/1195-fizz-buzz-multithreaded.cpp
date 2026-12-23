// Time: O(n) per thread
// Space: O(1)
// Topic: Concurrency, Condition Variable
class FizzBuzz {
public:
    FizzBuzz(int n) : n_(n) {}

    void fizz(function<void()> printFizz) {
        run([](int x) { return x % 3 == 0 && x % 5 != 0; }, [&](int) { printFizz(); });
    }

    void buzz(function<void()> printBuzz) {
        run([](int x) { return x % 3 != 0 && x % 5 == 0; }, [&](int) { printBuzz(); });
    }

    void fizzbuzz(function<void()> printFizzBuzz) {
        run([](int x) { return x % 15 == 0; }, [&](int) { printFizzBuzz(); });
    }

    void number(function<void(int)> printNumber) {
        run([](int x) { return x % 3 != 0 && x % 5 != 0; }, printNumber);
    }

private:
    template <typename Owns, typename Print>
    void run(Owns owns, const Print& print) {
        unique_lock<mutex> lock(mutex_);
        while (true) {
            // Finishing must also satisfy the predicate, or idle threads never exit.
            advanced_.wait(lock, [&] { return current_ > n_ || owns(current_); });
            if (current_ > n_) return;
            print(current_);
            ++current_;
            advanced_.notify_all();
        }
    }

    const int n_;
    mutex mutex_;
    condition_variable advanced_;
    int current_ = 1;
};
