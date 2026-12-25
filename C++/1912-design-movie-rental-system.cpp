// Time: O(e log e) construction, O(log e) per rent or drop, O(1) amortized per reported copy
// Space: O(e)
// Topic: Design, Hash Table, Ordered Set
class MovieRentingSystem {
public:
    MovieRentingSystem(int, vector<vector<int>>& entries) : available_(kMovies) {
        price_.reserve(entries.size() * 2);
        for (const auto& entry : entries) {
            price_[key(entry[0], entry[1])] = entry[2];
            available_[entry[1]].emplace(entry[2], entry[0]);
        }
    }

    vector<int> search(int movie) {
        vector<int> shops;
        for (const auto& [price, shop] : available_[movie]) {
            if (shops.size() == 5) break;
            shops.push_back(shop);
        }
        return shops;
    }

    void rent(int shop, int movie) {
        const int price = price_[key(shop, movie)];
        available_[movie].erase({price, shop});
        rented_.emplace(price, shop, movie);
    }

    void drop(int shop, int movie) {
        const int price = price_[key(shop, movie)];
        rented_.erase({price, shop, movie});
        available_[movie].emplace(price, shop);
    }

    vector<vector<int>> report() {
        vector<vector<int>> copies;
        for (const auto& [price, shop, movie] : rented_) {
            if (copies.size() == 5) break;
            copies.push_back({shop, movie});
        }
        return copies;
    }

private:
    static constexpr int kMovies = 10001;

    static long long key(int shop, int movie) { return static_cast<long long>(shop) * kMovies + movie; }

    unordered_map<long long, int> price_;
    // Unrented copies of each movie as (price, shop); rented ones as (price, shop, movie).
    vector<set<pair<int, int>>> available_;
    set<tuple<int, int, int>> rented_;
};
