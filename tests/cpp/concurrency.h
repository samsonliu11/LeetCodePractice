#pragma once

#include "test_util.h"

#include <csignal>
#include <unistd.h>

namespace test {

// Turns a deadlock into a failing exit status.
inline void watchdog(unsigned seconds) {
    signal(SIGALRM, [](int) {
        const char message[] = "watchdog expired: possible deadlock\n";
        const ssize_t written = write(STDERR_FILENO, message, sizeof(message) - 1);
        _exit(written >= 0 ? 2 : 3);
    });
    alarm(seconds);
}

// Starts the bodies in random order with random start delays, then joins them all.
inline void run_threads(vector<function<void()>> bodies) {
    shuffle(bodies.begin(), bodies.end(), rng());
    vector<thread> threads;
    threads.reserve(bodies.size());
    for (function<void()>& body : bodies) {
        const int delay = rand_int(0, 3) == 0 ? rand_int(1, 200) : 0;
        threads.emplace_back([body = std::move(body), delay] {
            if (delay) this_thread::sleep_for(chrono::microseconds(delay));
            body();
        });
    }
    for (thread& worker : threads) worker.join();
}

}  // namespace test
