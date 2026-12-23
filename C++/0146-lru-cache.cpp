// Time: O(1) expected per get/put
// Space: O(capacity)
// Topic: Hash Table, Doubly-Linked List
class LRUCache {
public:
    LRUCache(int capacity) : capacity_(capacity) {}

    int get(int key) {
        const auto found = index_.find(key);
        if (found == index_.end()) return -1;
        touch(found->second);
        return found->second->second;
    }

    void put(int key, int value) {
        const auto found = index_.find(key);
        if (found != index_.end()) {
            found->second->second = value;
            touch(found->second);
            return;
        }
        if (index_.size() == capacity_) {
            index_.erase(entries_.back().first);
            entries_.pop_back();
        }
        entries_.emplace_front(key, value);
        index_[key] = entries_.begin();
    }

private:
    using Entry = list<pair<int, int>>::iterator;

    // splice relinks the node, so stored iterators stay valid.
    void touch(Entry entry) { entries_.splice(entries_.begin(), entries_, entry); }

    const size_t capacity_;
    list<pair<int, int>> entries_;
    unordered_map<int, Entry> index_;
};
