// Time: O(1) critical-section work per wake-up
// Space: O(1)
// Topic: Concurrency, Barrier
class H2O {
public:
    H2O() {}

    void hydrogen(function<void()> releaseHydrogen) { bond(hydrogen_, 2, releaseHydrogen); }
    void oxygen(function<void()> releaseOxygen) { bond(oxygen_, 1, releaseOxygen); }

private:
    void bond(int& admitted, int limit, const function<void()>& release) {
        unique_lock<mutex> lock(mutex_);
        stateChanged_.wait(lock, [&] { return admitted < limit; });
        ++admitted;
        if (hydrogen_ + oxygen_ == 3) stateChanged_.notify_all();
        stateChanged_.wait(lock, [&] { return hydrogen_ + oxygen_ == 3; });
        release();
        // Admission reopens only after the whole molecule has been released.
        if (++released_ == 3) {
            hydrogen_ = oxygen_ = released_ = 0;
            stateChanged_.notify_all();
        }
    }

    mutex mutex_;
    condition_variable stateChanged_;
    int hydrogen_ = 0;
    int oxygen_ = 0;
    int released_ = 0;
};
