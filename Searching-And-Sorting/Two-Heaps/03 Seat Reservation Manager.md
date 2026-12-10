# LC 1845: Seat Reservation Manager

**Pattern Trigger:**

* You need to design a data structure that repeatedly fetches and removes the **smallest available ID/resource** (`reserve()`), while allowing previously used IDs to be returned to the pool (`unreserve()`).
* Standard Min-Heap design problem—with a classic **Lazy Initialization** optimization to eliminate $\mathcal{O}(N)$ constructor overhead when $N$ is large (e.g., $10^5$) but the number of operations $M$ is smaller.

---

### Optimization Progression

#### Approach 1: Brute Force (Linear Scan Array)
Maintain a boolean/integer array `arr` of size $N + 1$ marking each seat as available (`-1`) or reserved (`1`).
* **`reserve()`:** Scan from `1` to `n` to find the first `-1`. ($\mathcal{O}(N)$ per call $\rightarrow$ **TLE** when $N, M \le 10^5$).
* **`unreserve(seatNumber)`:** Directly flip `arr[seatNumber] = -1`. ($\mathcal{O}(1)$).

```cpp
class SeatManager {
public:
    vector<int> arr;

    SeatManager(int n) {
        arr.assign(n + 1, -1);
    }

    // TC: O(N) per call -> O(M * N) total
    int reserve() {
        for (int i = 1; i < arr.size(); i++) {
            if (arr[i] == -1) {
                arr[i] = 1;
                return i;
            }
        }
        return -1;
    }

    // TC: O(1)
    void unreserve(int seatNumber) {
        arr[seatNumber] = -1;
    }
};
```

---

#### Approach 2: Pre-populated Min-Heap
Push all seats $1 \dots n$ into a Min-Heap in the constructor so the smallest available seat is always at `pq.top()`.
* **Drawback:** Pays an upfront $\mathcal{O}(N \log N)$ time and $\mathcal{O}(N)$ space cost in the constructor, even if `reserve()` is only called a handful of times.

```cpp
class SeatManager {
public:
    priority_queue<int, vector<int>, greater<int>> pq;

    // TC: O(N log N) upfront
    SeatManager(int n) {
        for (int i = 1; i <= n; i++) {
            pq.push(i);
        }
    }

    // TC: O(log N)
    int reserve() {
        int seat = pq.top();
        pq.pop();
        return seat;
    }

    // TC: O(log N)
    void unreserve(int seatNumber) {
        pq.push(seatNumber);
    }
};
```

---

#### Approach 3: Optimal — Lazy Min-Heap + `seatMarker`
**Key Insight:** Seats that have *never* been reserved yet are strictly sequential ($1, 2, 3, \dots$). You don't need to store them in a heap at all!
* Use an integer `seatMarker` (starting at `1`) to represent the smallest **never-before-reserved** seat.
* Use a Min-Heap `pq` **only** to store seats that were reserved and later **unreserved** (guaranteed to be $< \text{seatMarker}$).
* On `reserve()`: If `pq` is non-empty, pop and return `pq.top()` (since any returned seat is strictly smaller than `seatMarker`). Otherwise, return `seatMarker++` in $\mathcal{O}(1)$ time.

```cpp
class SeatManager {
public:
    priority_queue<int, vector<int>, greater<int>> pq;
    int seatMarker;

    // TC: O(1) — zero upfront allocation!
    SeatManager(int n) {
        seatMarker = 1;
    }

    // TC: O(1) if pq is empty, O(log M) otherwise
    int reserve() {
        if (!pq.empty()) {
            int seat = pq.top();
            pq.pop();
            return seat;
        }
        return seatMarker++;
    }

    // TC: O(log M)
    void unreserve(int seatNumber) {
        pq.push(seatNumber);
    }
};
```

---

### Complexity Comparison

Let $N$ be the total number of seats and $M$ be the total number of `reserve()` / `unreserve()` calls.

| Approach | Constructor | `reserve()` | `unreserve()` | Space Complexity |
| :--- | :--- | :--- | :--- | :--- |
| **1. Array Scan (Brute Force)** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ |
| **2. Pre-populated Min-Heap** | $\mathcal{O}(N \log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ |
| **3. Lazy Min-Heap + Marker** | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ or $\mathcal{O}(\log M)$ | $\mathcal{O}(\log M)$ | $\mathcal{O}(M)$ |

### Key Takeaways & C++ Notes
1. **Why `pq.top()` is Always Smaller than `seatMarker`:** A seat can only be unreserved after it has been reserved, which means `seatMarker` has already moved past it. Therefore, every element inside `pq` is strictly less than `seatMarker`.
2. **Contract Assumption:** LC 1845 guarantees `unreserve(seatNumber)` is only called on currently reserved seats. In a production system where duplicate `unreserve()` calls could happen, you would swap `priority_queue` for `std::set<int>` to automatically deduplicate returned seats.