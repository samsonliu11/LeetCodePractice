#pragma once

#include "leetcode.h"

#include <cstdlib>
#include <ctime>

namespace test {

inline int checks = 0;
inline int failures = 0;

inline string show(bool value) { return value ? "true" : "false"; }
inline string show(int value) { return to_string(value); }
inline string show(long long value) { return to_string(value); }
inline string show(const string& value) { return "\"" + value + "\""; }

template <typename T>
string show(const vector<T>& values) {
    string out = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i) out += ",";
        out += show(values[i]);
    }
    return out + "]";
}

inline void record(bool ok, const char* expr, const char* file, int line, const string& detail = "") {
    ++checks;
    if (ok) return;
    ++failures;
    if (failures <= 20) {
        cerr << file << ":" << line << ": check failed: " << expr;
        if (!detail.empty()) cerr << " (" << detail << ")";
        cerr << "\n";
    }
}

inline int finish(const char* name) {
    cout << name << ": " << checks << " checks, " << failures << " failures\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

inline mt19937& rng() {
    static mt19937 engine([] {
        const char* seed = getenv("TEST_SEED");
        return seed ? static_cast<unsigned>(strtoul(seed, nullptr, 10)) : 20261215u;
    }());
    return engine;
}

inline int rand_int(int lo, int hi) {
    return uniform_int_distribution<int>(lo, hi)(rng());
}

inline ListNode* make_list(const vector<int>& values) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int value : values) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return dummy.next;
}

inline vector<int> list_values(const ListNode* head) {
    vector<int> values;
    for (; head; head = head->next) values.push_back(head->val);
    return values;
}

inline void free_list(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

// Builds a tree from LeetCode level-order notation; nullopt marks a missing child.
inline TreeNode* make_tree(const vector<optional<int>>& level) {
    if (level.empty() || !level[0]) return nullptr;
    TreeNode* root = new TreeNode(*level[0]);
    queue<TreeNode*> pending;
    pending.push(root);
    size_t i = 1;
    while (!pending.empty() && i < level.size()) {
        TreeNode* node = pending.front();
        pending.pop();
        if (i < level.size() && level[i]) {
            node->left = new TreeNode(*level[i]);
            pending.push(node->left);
        }
        ++i;
        if (i < level.size() && level[i]) {
            node->right = new TreeNode(*level[i]);
            pending.push(node->right);
        }
        ++i;
    }
    return root;
}

inline void free_tree(TreeNode* root) {
    vector<TreeNode*> stack;
    if (root) stack.push_back(root);
    while (!stack.empty()) {
        TreeNode* node = stack.back();
        stack.pop_back();
        if (node->left) stack.push_back(node->left);
        if (node->right) stack.push_back(node->right);
        delete node;
    }
}

template <typename F>
double elapsed_ms(F&& body) {
    // Process CPU time, so parallel validation jobs do not inflate the measurement.
    const clock_t start = clock();
    body();
    return 1000.0 * static_cast<double>(clock() - start) / CLOCKS_PER_SEC;
}

#if defined(__SANITIZE_ADDRESS__)
inline constexpr bool sanitized = true;
#elif defined(__has_feature)
inline constexpr bool sanitized = __has_feature(address_sanitizer);
#else
inline constexpr bool sanitized = false;
#endif

}  // namespace test

#define CHECK(expr) ::test::record(static_cast<bool>(expr), #expr, __FILE__, __LINE__)
// Time bounds hold for the optimized build; sanitizer builds run several times slower.
#define CHECK_FAST(ms, limit) CHECK(::test::sanitized || (ms) < (limit))
#define CHECK_EQ(actual, expected)                                                            \
    do {                                                                                      \
        const auto& check_actual_ = (actual);                                                 \
        const auto& check_expected_ = (expected);                                             \
        ::test::record(check_actual_ == check_expected_, #actual " == " #expected, __FILE__, \
                       __LINE__,                                                              \
                       "got " + ::test::show(check_actual_) + ", expected " +                 \
                           ::test::show(check_expected_));                                    \
    } while (0)
