# LC 152: Maximum Product Subarray

## Pattern
**Modified Kadane's Algorithm (`currMax` & `currMin`)** vs. **Prefix/Suffix Product (Zero-Free Chunk Observation)**.

## Core Intuition
Unlike Maximum Subarray Sum (LC 53), a negative product cannot simply be discarded—multiplying it by another negative number can flip it into the largest positive product. Meanwhile, `0`s act as hard walls that split the array into independent subarrays.

### Approach 1: Modified Kadane's Algorithm
At every index `i`, maintain both:
* `currMax`: the maximum product of a subarray ending at `i`.
* `currMin`: the minimum (most negative) product of a subarray ending at `i`.

Whenever `nums[i] < 0`, multiplying flips the sign—turning the largest product into the smallest and vice versa—so we `swap(currMax, currMin)` before updating. Zeros reset `currMax` and `currMin` to `0` automatically, and `max(nums[i], nums[i] * currMax)` starts fresh on the next element.

### Approach 2 & 3: Prefix & Suffix Products (Observational)
Inside any zero-free chunk:
* **Even number of negatives:** The product of the entire chunk is positive and optimal.
* **Odd number of negatives:** Dropping either the prefix up to the **first negative** (leaving a **suffix**) or the suffix from the **last negative** onward (leaving a **prefix**) yields the maximum positive product.

Resetting `prefixMax = 1` / `suffixMax = 1` when they equal `0` at the **start** of the next iteration (One-Pass) allows `0` itself to be recorded into `maxProd` cleanly without needing extra patches.

---

## C++ Implementations

### 1. Modified Kadane's Algorithm ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
#include <bits/stdc++.h>
using namespace std;

// Kadane's Algo
// TC: O(N)
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        int currMin = 1, currMax = 1;
        int maxProd = INT_MIN;

        for (int i = 0; i < n; i++) {
            if (nums[i] < 0)
                swap(currMax, currMin);

            currMax = max(nums[i], nums[i] * currMax);
            currMin = min(nums[i], nums[i] * currMin);

            maxProd = max(maxProd, max(currMax, currMin));
        }

        return maxProd;
    }
};
```

### 2. One-Pass Prefix & Suffix Product ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
// Observational + Intuitive
// One Pass PrefixMax + SuffixMax Computation
// TC: O(N)
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        int prefixMax = 1, suffixMax = 1;
        int maxProd = INT_MIN;
        for (int i = 0; i < n; i++) {
            if (prefixMax == 0) prefixMax = 1;
            if (suffixMax == 0) suffixMax = 1;

            prefixMax *= nums[i];
            suffixMax *= nums[n - i - 1];

            maxProd = max(maxProd, max(prefixMax, suffixMax));
        }

        return maxProd;
    }
};
```

### 3. Two-Pass Prefix & Suffix Product ($\mathcal{O}(2N)$ Time, $\mathcal{O}(1)$ Space)
```cpp
// Observational + Intuitive
// TC: O(2N)
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        int prefixMax = 1;
        int maxProd = INT_MIN;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                prefixMax = 1;
                continue;
            }

            prefixMax *= nums[i];
            maxProd = max(prefixMax, maxProd);
        }

        int suffixMax = 1;
        for (int i = n - 1; i >= 0; i--) {
            if (nums[i] == 0) {
                suffixMax = 1;
                continue;
            }

            suffixMax *= nums[i];
            maxProd = max(suffixMax, maxProd);
        }

        return max(maxProd, 0);
    }
};
```

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity | Passes |
| :--- | :---: | :---: | :---: |
| **Modified Kadane's** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 |
| **One-Pass Prefix/Suffix** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 |
| **Two-Pass Prefix/Suffix** | $\mathcal{O}(N)$ ($\mathcal{O}(2N)$) | $\mathcal{O}(1)$ | 2 |

## Edge Cases & Notes
* **Single negative element (`[-2]`):** Guarded by `if (n == 1) return nums[0];` (and handled naturally by Kadane's and One-Pass Prefix/Suffix).
* **Zeros separating negatives (`[-2, 0, -1]`):** Returns `0` because any subarray with `0` beats the negative single-element subarrays.
* **Overflow note:** For extreme inputs with long runs of non-zero integers, using `double` for running products prevents 32-bit signed integer overflow.