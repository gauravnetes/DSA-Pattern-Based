# LC 146: LRU Cache

## Pattern
**Hash Map + Doubly Linked List (`std::list`)** for $\mathcal{O}(1)$ lookup, promotion, and eviction.

## Core Intuition
An LRU (Least Recently Used) Cache needs to do three things in $\mathcal{O}(1)$ time:
1. **Lookup by key (`get`):** Handled by `unordered_map`.
2. **Promote a key to Most Recently Used (MRU):** Handled by `std::list` (Doubly Linked List) via `erase(iterator)` + `push_front(key)`.
3. **Evict the Least Recently Used (LRU) key when capacity is exceeded:** The oldest key always sits at `dll.back()`, so we erase it from `mp` and call `dll.pop_back()`.

### Why `unordered_map<int, pair<list<int>::iterator, int>>` Works
* `dll` stores **keys** in recency order: **front = MRU**, **back = LRU**.
* `mp[key]` stores `{iterator_to_node_in_dll, value}`.
* Because `mp[key].first` holds the direct address (`list<int>::iterator`) of that key's node in `dll`, calling `dll.erase(mp[key].first)` deletes the node in **$\mathcal{O}(1)$** without traversing the list.
* After pushing the key to the front (`dll.push_front(key)`), we update `mp[key].first = dll.begin()` so the stored iterator stays valid.

---

## C++ Implementations

### 1. Optimal Approach: `unordered_map` + `std::list` ($\mathcal{O}(1)$ per operation)
```cpp
// TC: O(1) per get/put -> Direct iterator lookup + O(1) erase/push_front in DLL
// SC: O(capacity) -> Map + DLL store at most `capacity` entries
class LRUCache {
public:
    list<int> dll; // Front = MRU, Back = LRU
    unordered_map<int, pair<list<int>::iterator, int>> mp; // {key, {iterator, val}}
    int n;

    LRUCache(int capacity) {
        n = capacity;
    }

    void makeRecentlyUsed(int key) {
        dll.erase(mp[key].first);    // O(1) removal using stored iterator
        dll.push_front(key);         // Move key to MRU position
        mp[key].first = dll.begin(); // Update stored iterator to new front
    }

    int get(int key) {
        if (mp.find(key) == mp.end())
            return -1;

        makeRecentlyUsed(key);
        return mp[key].second;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) { // Key already exists: update value & promote
            mp[key].second = value;
            makeRecentlyUsed(key);
        } else { // New key: insert at front & decrement remaining capacity
            dll.push_front(key);
            mp[key] = {dll.begin(), value};
            n--;
        }

        if (n < 0) { // Capacity exceeded: evict LRU entry from back
            mp.erase(dll.back());
            dll.pop_back();
            n++;
        }
    }
};
```

### 2. Brute-Force Approach: `std::vector` ($\mathcal{O}(N)$ per operation)
```cpp
// TC: O(N) per get/put (O(Q * N) over Q operations) -> linear scan + vector::erase() shifting
// SC: O(N) -> single vector of size at most `capacity`
class LRUCache {
public:
    vector<pair<int, int>> cache; // Front = LRU, Back = MRU
    int n;

    LRUCache(int capacity) {
        n = capacity;
    }

    int get(int key) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache[i].first == key) {
                int val = cache[i].second;
                pair<int, int> temp = cache[i];
                cache.erase(cache.begin() + i); // O(N) shift
                cache.push_back(temp);          // Move to MRU (back)
                return val;
            }
        }
        return -1;
    }

    void put(int key, int value) {
        for (int i = 0; i < cache.size(); i++) {
            if (cache[i].first == key) {
                cache.erase(cache.begin() + i);
                cache.push_back({key, value});
                return;
            }
        }

        if (cache.size() >= n) {
            cache.erase(cache.begin()); // Evict LRU (front)
        }

        cache.push_back({key, value});
    }
};
```

---

## Complexity Analysis

| Approach | `get(key)` | `put(key, val)` | Space Complexity |
| :--- | :---: | :---: | :---: |
| **`unordered_map` + `std::list`** | $\mathcal{O}(1)$ avg | $\mathcal{O}(1)$ avg | $\mathcal{O}(\text{capacity})$ |
| **`std::vector` (Brute Force)** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(\text{capacity})$ |

## Edge Cases & Notes
* **Updating an existing key in `put`:** Does **not** decrease `n` (capacity count) because the total number of keys in the cache stays unchanged—it only updates the value and promotes the key to MRU.
* **Eviction order:** Always call `mp.erase(dll.back())` **before** `dll.pop_back()`, otherwise you lose the key needed to erase from the map.
* **`std::list::splice` optimization:** In `makeRecentlyUsed`, `dll.splice(dll.begin(), dll, mp[key].first)` moves the node to the front in-place without deallocating/reallocating a list node (and keeps the iterator valid automatically).