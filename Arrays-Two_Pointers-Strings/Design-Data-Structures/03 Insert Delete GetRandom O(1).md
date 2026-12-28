# LC 380: Insert Delete GetRandom O(1)

## Pattern
**Dynamic Array (`std::vector`) + Hash Map (`unordered_map<val, index>`) with Swap-and-Pop**.

## Core Intuition
No single standard data structure gives $\mathcal{O}(1)$ for all three operations:
* **`std::vector`** gives $\mathcal{O}(1)$ `getRandom()` (via random index access) and $\mathcal{O}(1)$ `push_back` / `pop_back`, but $\mathcal{O}(N)$ search and middle deletion.
* **`unordered_map`** gives $\mathcal{O}(1)$ lookup, insert, and delete, but cannot pick a uniformly random element in $\mathcal{O}(1)$.

Combining both bridges the gap:
1. **`insert(val)`:** Append `val` to the back of `vec` and store its index in `mp[val] = vec.size() - 1`.
2. **`remove(val)` (Swap-and-Pop Trick):** Deleting from the middle of a vector shifts elements in $\mathcal{O}(N)$. Instead, overwrite `vec[idx]` with `vec.back()`, update `mp[lastEl] = idx`, call `vec.pop_back()`, and erase `val` from `mp`—all in $\mathcal{O}(1)$.
3. **`getRandom()`:** Pick a uniform index `rand() % vec.size()` and return `vec[rIdx]`.

## C++ Implementation
```cpp
class RandomizedSet {
public:
    vector<int> vec;
    unordered_map<int, int> mp; // {val -> index in vec}

    RandomizedSet() {}

    bool insert(int val) {
        if (mp.find(val) != mp.end())
            return false;

        vec.push_back(val);
        mp[val] = vec.size() - 1;
        return true;
    }

    bool remove(int val) {
        if (mp.find(val) == mp.end())
            return false;

        int idx = mp[val];
        int lastEl = vec.back();

        vec[idx] = lastEl;  // Overwrite target slot BEFORE pop_back()
        mp[lastEl] = idx;   // Update moved element's index

        vec.pop_back();     // O(1) removal from the back
        mp.erase(val);      // Erase target AFTER updating mp[lastEl]

        return true;
    }

    int getRandom() {
        int rIdx = rand() % vec.size();
        return vec[rIdx];
    }
};
```

## Complexity Analysis

| Operation | Time Complexity | Space Complexity |
| :--- | :---: | :---: |
| `insert(val)` | $\mathcal{O}(1)$ avg | $\mathcal{O}(1)$ |
| `remove(val)` | $\mathcal{O}(1)$ avg | $\mathcal{O}(1)$ |
| `getRandom()` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |

* **Overall Space Complexity:** $\mathcal{O}(N)$ for $N$ stored elements across `vec` and `mp`.

## Edge Cases & Pitfalls
* **Order of `vec[idx] = lastEl` vs. `vec.pop_back()`:** Always write `vec[idx] = lastEl` **before** `vec.pop_back()`. If `val` is the last (or only) element in `vec`, calling `vec.pop_back()` first shrinks `vec` so `idx` is now out-of-bounds, causing a heap-buffer-overflow when writing `vec[idx] = lastEl`.
* **Order of `mp[lastEl] = idx` vs. `mp.erase(val)`:** Always call `mp.erase(val)` **after** `mp[lastEl] = idx`. When `val == lastEl` (removing the last element), doing `mp.erase(val)` first and `mp[lastEl] = idx` second would accidentally re-insert the deleted element back into the map.