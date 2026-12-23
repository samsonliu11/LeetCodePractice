// Time: O(1) expected per operation for bounded key length
// Space: O(k) for k distinct keys
// Topic: Hash Table, Doubly-Linked List
class AllOne {
public:
    AllOne() {}

    void inc(string key) {
        const auto found = position_.find(key);
        if (found == position_.end()) {
            if (buckets_.empty() || buckets_.front().count != 1) buckets_.push_front({1, {}});
            buckets_.front().keys.insert(key);
            position_[key] = buckets_.begin();
            return;
        }
        const auto from = found->second;
        auto to = next(from);
        if (to == buckets_.end() || to->count != from->count + 1) {
            to = buckets_.insert(to, {from->count + 1, {}});
        }
        to->keys.insert(key);
        found->second = to;
        removeFrom(from, key);
    }

    void dec(string key) {
        const auto found = position_.find(key);
        if (found == position_.end()) return;
        const auto from = found->second;
        if (from->count == 1) {
            position_.erase(found);
        } else {
            auto to = from;
            if (from == buckets_.begin() || prev(from)->count != from->count - 1) {
                to = buckets_.insert(from, {from->count - 1, {}});
            } else {
                to = prev(from);
            }
            to->keys.insert(key);
            found->second = to;
        }
        removeFrom(from, key);
    }

    string getMaxKey() { return buckets_.empty() ? "" : *buckets_.back().keys.begin(); }
    string getMinKey() { return buckets_.empty() ? "" : *buckets_.front().keys.begin(); }

private:
    // Buckets are non-empty and strictly increasing by count.
    struct Bucket {
        int count;
        unordered_set<string> keys;
    };

    void removeFrom(list<Bucket>::iterator bucket, const string& key) {
        bucket->keys.erase(key);
        if (bucket->keys.empty()) buckets_.erase(bucket);
    }

    list<Bucket> buckets_;
    unordered_map<string, list<Bucket>::iterator> position_;
};
