// Time: O(1) per call, excluding lock waits
// Space: O(1)
// Topic: Concurrency, Lock Ordering
class DiningPhilosophers {
public:
    DiningPhilosophers() {}

    void wantsToEat(int philosopher,
                    function<void()> pickLeftFork,
                    function<void()> pickRightFork,
                    function<void()> eat,
                    function<void()> putLeftFork,
                    function<void()> putRightFork) {
        const int left = philosopher;
        const int right = (philosopher + 1) % 5;
        // A global acquisition order makes a circular wait impossible.
        lock_guard<mutex> first(forks_[min(left, right)]);
        lock_guard<mutex> second(forks_[max(left, right)]);
        pickLeftFork();
        pickRightFork();
        eat();
        putLeftFork();
        putRightFork();
    }

private:
    array<mutex, 5> forks_;
};
