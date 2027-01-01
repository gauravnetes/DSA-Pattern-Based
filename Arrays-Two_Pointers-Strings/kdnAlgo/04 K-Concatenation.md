# LC 1191: K-Concatenation Maximum Sum

## Pattern

**Kadane's Algorithm + Mathematical Case Reduction (At Most 2 Copies)**.

## Core Intuition

Physically concatenating `arr` $k$ times takes $\mathcal{O}(N \cdot K)$ memory and time, which fails for $N, K \le 10^5$ ($N \cdot K \le 10^{10}$). Instead, we only ever need to run Kadane's algorithm on at most **2 copies** of `arr`:

1. **`k == 1`:** Run standard Kadane's on **1 copy** of `arr`.
2. **`k >= 2` and `totalSum <= 0`:** Any middle copies only add $\le 0$ to the sum, so the optimal subarray is either inside a single copy or bridges the boundary between two adjacent copies. The answer is simply Kadane's on **2 copies**.
3. **`k >= 2` and `totalSum > 0`:** Every one of the $(k - 2)$ middle copies contributes free positive sum (`totalSum`). The optimal subarray takes the best suffix of the first copy, all $(k - 2)$ middle copies, and the best prefix of the last copy—which equals:

$$\text{ans} = \text{kadane}(2\text{ copies}) + (k - 2) \times \text{totalSum}$$

*Note: LC 1191 explicitly allows an **empty subarray** (sum = `0`), so initializing `currSum = 0, maxSum = 0` handles all-negative arrays automatically.*

---

## C++ Implementations

### 1. Optimal: Two-Copy Kadane's ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)

```cpp
#include <bits/stdc++.h>
using namespace std;

// Optimal Two-Copy Kadane's
// TC: O(N)
// SC: O(1)
class Solution {
public:
    static constexpr int MOD = 1e9 + 7;
    typedef long long ll;
    int n;

    ll kdnAlgo(vector<int>& nums, int copies) {
        ll currSum = 0;
        ll maxSum = 0; // Empty subarray (0) is allowed

        for (int i = 0; i < copies * n; i++) {
            ll currVal = nums[i % n];
            currSum = max(currSum + currVal, currVal);
            maxSum = max(currSum, maxSum);
        }

        return maxSum;
    }

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        n = arr.size();

        if (k == 1)
            return (int)(kdnAlgo(arr, 1) % MOD);

        ll totalSum = accumulate(arr.begin(), arr.end(), 0LL);
        ll twoCopyMax = kdnAlgo(arr, 2);

        if (totalSum <= 0)
            return (int)(twoCopyMax % MOD);

        ll maxSum = twoCopyMax + 1LL * (k - 2) * totalSum;

        return (int)(maxSum % MOD);
    }
};
```

### 2. Brute Force with Virtual Indexing ($\mathcal{O}(N \cdot K)$ Time, $\mathcal{O}(1)$ Space — TLE on Max Constraints)

Avoids MLE by indexing `arr[i % n]` instead of allocating a concatenated array.

```cpp
// Virtual-Index Brute Force
// TC: O(N * K) -> TLE for large N, K
// SC: O(1)
class Solution {
public:
    static constexpr int MOD = 1e9 + 7;
    typedef long long ll;

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        int n = arr.size();
        ll totalLen = 1LL * n * k;

        ll currSum = 0;
        ll maxSum = 0;

        for (ll i = 0; i < totalLen; i++) {
            ll currVal = arr[i % n];
            currSum = max(currSum + currVal, currVal);
            maxSum = max(maxSum, currSum);
        }

        return (int)(maxSum % MOD);
    }
};
```

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity | Verdict |
| :--- | :---: | :---: | :--- |
| **Physical Concatenation** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(N \cdot K)$ | MLE / TLE |
| **Virtual-Index Brute Force** | $\mathcal{O}(N \cdot K)$ | $\mathcal{O}(1)$ | TLE |
| **Two-Copy Kadane's** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | **Optimal (AC)** |

---

## Key C++ Pitfalls & Debugging Notes

* **Cast Precedence:** `(int)maxSum % MOD` is parsed as `((int)maxSum) % MOD`, overflowing 32-bit `int` *before* taking modulo. Always write `(int)(maxSum % MOD)`.
* **Operator Precedence:** `1LL * k - 2 * totalSum` is parsed as `(1LL * k) - (2 * totalSum)`. Always parenthesize `(k - 2)`: `1LL * (k - 2) * totalSum`.
* **Intermediate Overflow (`1LL` / `0LL`):**
  * Use `0LL` in `accumulate(arr.begin(), arr.end(), 0LL)` so the sum accumulates in 64-bit `long long`.
  * Store `totalSum` and `twoCopyMax` as `ll` (not `int`) to avoid silent truncation.
* **Base Case & Zero-Sum Guard:** Check `if (k == 1)` (not `n == 1`), and handle `totalSum <= 0` (including `totalSum == 0`).

---

## LC 1191 vs. LC 918 (Why 2-Copy Kadane's Fails for Circular Subarray)

| Property | LC 918 (Circular Subarray) | LC 1191 (K-Concatenation) |
| :--- | :--- | :--- |
| **Max subarray length** | $\le N$ (no element reused) | $\le N \cdot K$ (elements repeat across copies) |
| **Empty subarray (`0`) allowed?** | No (must be non-empty) | Yes |
| **2-Copy Kadane's valid?** | No — double-counts elements when length $> N$ | Yes — length $> N$ is valid |
| **Optimal $\mathcal{O}(N)$ trick** | `max(maxKadane, totalSum - minKadane)` | `twoCopyMax + max(0, k - 2) * max(0, totalSum)` |