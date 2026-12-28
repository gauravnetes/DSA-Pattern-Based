# LC 460: LFU Cache

## Pattern
**Hash Map (`key -> iterator`) + Frequency Map of Doubly Linked Lists (`freq -> std::list`)**.

## Core Intuition
An LFU (Least Frequently Used) Cache evicts the key with the **lowest access frequency**, breaking ties by evicting the **Least Recently Used (LRU)** key within that lowest frequency bucket.

We coordinate two data structures:
1. **`mp` (`unordered_map<int, list<vector<int>>::iterator>`):** Maps each `key` directly to its node iterator `{key, val, counter}` inside `freq`, enabling direct $\mathcal{O}(1)$ list removal.
2. **`freq` (`map<int, list<vector<int>>>`):** Groups entries by their access frequency `counter`.
   * Because `std::map` is sorted by key, `freq.begin()` always points to the **minimum frequency** bucket.
   * Within each bucket's `std::list`, **front = MRU** and **back = LRU**.
   * When a key is accessed (`get` or updated in `put`), `makeMostFrequentlyUsed` removes it from `freq[f]`, cleans up `freq[f]` if empty, inserts it at the front of `freq[f + 1]`, and updates `mp[key]`.
   * When capacity is full and a new key arrives, we evict `freq.begin()->second.back()` (lowest frequency, least recently used), then insert the new key at `freq[1].push_front(...)`.

## C++ Implementation
```cpp
class LFUCache {
public:
    int cap;
    int size;

    unordered_map<int, list<vector<int>>::iterator> mp; // {key, Address}
    map<int, list<vector<int>>> freq; // {counter, list of {key, val, counter}}

    LFUCache(int capacity) {
        cap = capacity;
        size = 0;
    }

    void makeMostFrequentlyUsed(int key) {
        auto &vec = *(mp[key]);
        int val = vec[1];
        int f = vec[2]; // counter

        freq[f].erase(mp[key]); // Delete node directly via stored iterator
        if (freq[f].empty())
            freq.erase(f);

        f++; // Increment frequency
        freq[f].push_front({key, val, f});
        mp[key] = freq[f].begin(); // Update stored iterator in map
    }

    int get(int key) {
        if (mp.find(key) == mp.end())
            return -1;

        auto vec = *(mp[key]); // {key, val, counter}
        int val = vec[1];

        makeMostFrequentlyUsed(key);
        return val;
    }

    void put(int key, int val) {
        if (cap == 0)
            return;

        if (mp.find(key) != mp.end()) { // Already present: update val & frequency
            auto &vec = *(mp[key]);
            vec[1] = val;
            makeMostFrequentlyUsed(key);
        } else if (size < cap) { // New entry with available capacity
            size++;
            freq[1].push_front(vector<int>({key, val, 1}));
            mp[key] = freq[1].begin();
        } else { // Capacity full: evict LFU (and LRU on tie)
            auto &_list = freq.begin()->second; // Must be a reference!
            int keyToDel = _list.back()[0];
            _list.pop_back();

            if (_list.empty())
                freq.erase(freq.begin()->first);

            freq[1].push_front({key, val, 1});
            mp.erase(keyToDel);
            mp[key] = freq[1].begin();
        }
    }
};
```

## Complexity Analysis
* **Time Complexity:**
  * `get(key)`: $\mathcal{O}(\log N)$ — `std::map` lookup/insertion/erasure on `freq`.
  * `put(key, val)`: $\mathcal{O}(\log N)$ — `std::map` operations on `freq`.
  * *($\mathcal{O}(1)$ Optimization: Replace `std::map` with `unordered_map<int, list<...>>` and track an `int minFreq` variable that increments when `freq[minFreq]` becomes empty and resets to `1` on fresh insertions.)*
* **Space Complexity:** $\mathcal{O}(\text{capacity})$ — at most `cap` entries stored across `mp` and `freq`.

## Edge Cases & Pitfalls
* **Taking `_list` by value instead of reference (`auto &_list`):** Writing `auto _list = freq.begin()->second;` copies the `std::list`. Calling `_list.pop_back()` only mutates the temporary copy, leaving a ghost node in `freq` that breaks all subsequent evictions.
* **Deleting empty frequency buckets:** Always erase `freq[f]` when it becomes empty so `freq.begin()` always points to a non-empty minimum-frequency bucket.
* **`capacity == 0`:** Guarded at the top of `put()` so no insertions or evictions occur.