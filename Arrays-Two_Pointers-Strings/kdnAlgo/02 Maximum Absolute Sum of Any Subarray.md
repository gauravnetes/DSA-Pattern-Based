# LC 1749: Maximum Absolute Sum of Any Subarray

## Pattern

**Dual Kadane's Algorithm (`maxSubarraySum` & `minSubarraySum`)** (or **Prefix Sum Range: `maxPrefix - minPrefix`**).

## Core Intuition

The absolute value $|S|$ of a subarray sum is maximized when $S$ is either:
1. **As large (positive) as possible** $\rightarrow$ found by standard **Max Kadane's** (`kdnAlgoMax`).
2. **As small (negative) as possible** $\rightarrow$ found by **Min Kadane's** (`kdnAlgoMin`).

Therefore, the maximum absolute sum over all subarrays is simply:

$$\text{ans} = \max\left(|\text{maxSubArrSum}|,\ |\text{minSubArrSum}|\right)$$

*Note: Although LC 1749 allows an empty subarray (sum = `0`), taking `abs(...)` guarantees the result is always $\ge 0$, so non-empty Kadane's already handles every case cleanly.*

---

## C++ Implementations

### 1. Two-Pass Dual Kadane's ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)

```cpp
#include <bits/stdc++.h>
using namespace std;

// Two-Pass Dual Kadane's
// TC: O(2N) -> O(N)
// SC: O(1)
class Solution {
public:
    int n;

    int kdnAlgoMax(vector<int>& nums) {
        int currSubArrSum = nums[0];
        int maxSubArrSum = nums[0];

        for (int i = 1; i < n; i++) {
            currSubArrSum = max(nums[i], currSubArrSum + nums[i]);
            maxSubArrSum = max(currSubArrSum, maxSubArrSum);
        }

        return maxSubArrSum;
    }

    int kdnAlgoMin(vector<int>& nums) {
        int currSubArrSum = nums[0];
        int minSubArrSum = nums[0];

        for (int i = 1; i < n; i++) {
            currSubArrSum = min(nums[i], currSubArrSum + nums[i]);
            minSubArrSum = min(currSubArrSum, minSubArrSum);
        }

        return minSubArrSum;
    }

    int maxAbsoluteSum(vector<int>& nums) {
        n = nums.size();
        int maxSubArrSum = kdnAlgoMax(nums);
        int minSubArrSum = kdnAlgoMin(nums);

        return max(abs(maxSubArrSum), abs(minSubArrSum));
    }
};
```

### 2. Bonus: One-Pass Prefix Sum Trick ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)

Any subarray sum is $P[j] - P[i]$, so $|P[j] - P[i]|$ is maximized by taking the gap between the highest and lowest prefix sums (starting from `0` for the empty prefix):

```cpp
// One-Pass Prefix Sum (maxPrefix - minPrefix)
// TC: O(N)
// SC: O(1)
class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {
        int prefix = 0, minPrefix = 0, maxPrefix = 0;

        for (int x : nums) {
            prefix += x;
            minPrefix = min(minPrefix, prefix);
            maxPrefix = max(maxPrefix, prefix);
        }

        return maxPrefix - minPrefix;
    }
};
```

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity | Passes |
| :--- | :---: | :---: | :---: |
| **Two-Pass Dual Kadane's** | $\mathcal{O}(N)$ ($\mathcal{O}(2N)$) | $\mathcal{O}(1)$ | 2 |
| **One-Pass Prefix Sum** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 |

---

## Edge Cases & Notes

* **All-positive array (`[1, 2, 3]`):** `maxSubArrSum = 6`, `minSubArrSum = 1` $\rightarrow$ `max(6, 1) = 6`.
* **All-negative array (`[-1, -2, -3]`):** `maxSubArrSum = -1`, `minSubArrSum = -6` $\rightarrow$ `max(1, 6) = 6`.
* **Single element (`[-5]`):** `max(abs(-5), abs(-5)) = 5`.
* **Overflow safety:** With $N \le 10^5$ and $|nums[i]| \le 10^4$, the maximum possible sum is $10^9$, which fits safely inside a 32-bit signed `int` (no `long long` needed).