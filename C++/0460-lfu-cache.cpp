// Time: O(1) expected per get/put
// Space: O(capacity)
// Topic: Hash Table, Doubly-Linked List
class LFUCache {
public:
    LFUCache(int capacity) : capacity_(capacity) {}

    int get(int key) {
        const auto found = entries_.find(key);
        if (found == entries_.end()) return -1;
        touch(found->second);
        return found->second.value;
    }

    void put(int key, int value) {
        const auto found = entries_.find(key);
        if (found != entries_.end()) {
            found->second.value = value;
            touch(found->second);
            return;
        }
        if (entries_.size() == capacity_) evict();
        list<int>& bucket = buckets_[1];
        bucket.push_front(key);
        entries_[key] = {value, 1, bucket.begin()};
        minFrequency_ = 1;
    }

private:
    struct Entry {
        int value;
        int frequency;
        list<int>::iterator position;
    };

    void touch(Entry& entry) {
        // References into an unordered_map survive the rehash operator[] may cause.
        list<int>& to = buckets_[entry.frequency + 1];
        list<int>& source = buckets_[entry.frequency];
        to.splice(to.begin(), source, entry.position);
        if (source.empty()) {
            buckets_.erase(entry.frequency);
            if (minFrequency_ == entry.frequency) ++minFrequency_;
        }
        ++entry.frequency;
    }

    void evict() {
        const auto bucket = buckets_.find(minFrequency_);
        entries_.erase(bucket->second.back());
        bucket->second.pop_back();
        if (bucket->second.empty()) buckets_.erase(bucket);
    }

    const size_t capacity_;
    int minFrequency_ = 0;
    unordered_map<int, Entry> entries_;
    unordered_map<int, list<int>> buckets_;
};
