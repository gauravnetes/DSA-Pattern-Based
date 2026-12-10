# Find Median from Data Stream (`MedianFinder`)

## Overview

The `MedianFinder` class efficiently tracks the median of a continuous stream of integers. Instead of sorting the entire collection on every insertion, it uses **two heaps** to partition the numbers into two balanced halves, allowing constant-time median lookups and logarithmic-time insertions.

---

## Core Approach: Two Heaps

We maintain two priority queues:

1. **Max-Heap (`left_maxH`)**: Stores the **smaller half** of the numbers. The largest element in this half is always at the top (`left_maxH.top()`).
2. **Min-Heap (`right_minH`)**: Stores the **larger half** of the numbers. The smallest element in this half is always at the top (`right_minH.top()`).

### Balancing Invariant
To retrieve the median in $O(1)$ time, we enforce the following size invariant after every insertion:

$$\text{size}(\text{left\_maxH}) = \text{size}(\text{right\_minH}) \quad \text{or} \quad \text{size}(\text{left\_maxH}) = \text{size}(\text{right\_minH}) + 1$$

- Every element in `left_maxH` is less than or equal to every element in `right_minH`.
- If the total number of elements $n$ is **odd**, `left_maxH` holds the extra element, so the median is `left_maxH.top()`.
- If $n$ is **even**, both heaps have the same size, so the median is the average of `left_maxH.top()` and `right_minH.top()`.

---

## Method Breakdown

### 1. `addNum(int num)`
1. **Insert into the appropriate heap**:
   - If `left_maxH` is empty or `num < left_maxH.top()`, push `num` into `left_maxH`.
   - Otherwise, push `num` into `right_minH`.
2. **Rebalance the heaps**:
   - If the size difference exceeds $1$ (meaning `left_maxH` has $2$ more elements than `right_minH`), move `left_maxH.top()` to `right_minH`.
   - Else if `left_maxH` has fewer elements than `right_minH`, move `right_minH.top()` to `left_maxH`.

### 2. `findMedian()`
- If both heaps are equal in size, return $\frac{\text{left\_maxH.top()} + \text{right\_minH.top()}}{2.0}$.
- Otherwise, return `left_maxH.top()`.

---

## Dry Run Example

Stream of inputs: `[1, 5, 2, 10]`

| Operation | `left_maxH` (Max-Heap) | `right_minH` (Min-Heap) | Median |
| :--- | :--- | :--- | :--- |
| `addNum(1)` | `[1]` | `[]` | `1.0` |
| `addNum(5)` | `[1]` | `[5]` | `(1 + 5) / 2 = 3.0` |
| `addNum(2)` | `[2, 1]` | `[5]` | `2.0` |
| `addNum(10)` | `[2, 1]` | `[5, 10]` | `(2 + 5) / 2 = 3.5` |

---

## C++ Implementation

```cpp
class MedianFinder {
public:
    priority_queue<int> left_maxH; 
    priority_queue<int, vector<int>, greater<int>> right_minH; 

    MedianFinder() {
        
    }
    
    void addNum(int num) {
        if(left_maxH.empty() || num < left_maxH.top()) {
            left_maxH.push(num); 
        } else {
            right_minH.push(num); 
        }

        if(abs((int) left_maxH.size() - (int) right_minH.size()) > 1) {
            right_minH.push(left_maxH.top()); 
            left_maxH.pop(); 
        } else if(left_maxH.size() < right_minH.size()) {
            left_maxH.push(right_minH.top()); 
            right_minH.pop(); 
        }
    }
    
    double findMedian() {
        if(left_maxH.size() == right_minH.size()) 
            return (double) (left_maxH.top() + right_minH.top()) / 2; 

        return (double) left_maxH.top(); 
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
```

---

## Complexity Analysis

Let $n$ be the total number of elements added via `addNum`.

| Operation | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| `addNum(int num)` | $O(\log n)$ | $O(1)$ auxiliary |
| `findMedian()` | $O(1)$ | $O(1)$ auxiliary |
| **Overall Storage** | — | $O(n)$ |

- **Time (`addNum`)**: Pushing to or popping from a binary heap takes $O(\log n)$ time. Each call performs at most two pushes and one pop.
- **Time (`findMedian`)**: Accessing the top of the heaps takes $O(1)$ time.
- **Space**: All $n$ elements from the stream are stored across the two heaps, requiring $O(n)$ space.

---

## Notes & Edge Cases

- **Integer Overflow**: In `findMedian()`, `(left_maxH.top() + right_minH.top())` can overflow a 32-bit signed `int` if values approach `INT_MAX`. To make it overflow-safe for arbitrary 32-bit integers, cast before adding:
  ```cpp
  return ((double)left_maxH.top() + right_minH.top()) / 2.0;
  ```
- **Rebalancing Condition**: Because `left_maxH.size()` is always kept $\ge$ `right_minH.size()` prior to each call, `abs((int)left_maxH.size() - (int)right_minH.size()) > 1` can only be triggered when `left_maxH.size() > right_minH.size() + 1`.