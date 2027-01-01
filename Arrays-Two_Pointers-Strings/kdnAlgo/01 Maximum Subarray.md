# LC 53: Maximum Subarray

## Pattern

**Kadane's Algorithm (1D Dynamic Programming / Greedy)**.

## Core Intuition

At every index `i`, we decide whether to:

1. **Extend** the previous subarray (`currSubArrSum + nums[i]`), **or**
2. **Start fresh** at the current element (`nums[i]`) if the running sum has become a burden (negative).

This gives the classic recurrence:

$$\text{currSubArrSum} = \max\left(\text{nums}[i],\ \text{currSubArrSum} + \text{nums}[i]\right)$$

We track the best sum seen across all ending indices in `maxSubArrSum`.

---

## C++ Implementation

### Standard Kadane's Algorithm ($\mathcal{O}(N)$ Time, $\mathcal{O}(1)$ Space)

```cpp
#include <bits/stdc++.h>
using namespace std;

// Standard Kadane's Algorithm
// TC: O(N)
// SC: O(1)
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();

        int currSubArrSum = nums[0];
        int maxSubArrSum = nums[0];

        for (int i = 1; i < n; i++) {
            currSubArrSum = max(nums[i], currSubArrSum + nums[i]);
            maxSubArrSum = max(currSubArrSum, maxSubArrSum);
        }

        return maxSubArrSum;
    }
};
```

---

## Complexity Analysis

| Approach | Time Complexity | Space Complexity | Passes |
| :--- | :---: | :---: | :---: |
| **Kadane's Algorithm** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | 1 |

---

## Edge Cases & Notes

* **All-negative array (`[-3, -2, -5]`):** Initializing `currSubArrSum` and `maxSubArrSum` to `nums[0]` (instead of `0`) ensures we return the least negative element (`-2`) rather than illegally returning `0` (empty subarray).
* **Single element (`[-1]`):** The loop doesn't execute and it immediately returns `nums[0]`.
* **Overflow safety:** With $N \le 10^5$ and $|nums[i]| \le 10^4$, the maximum possible sum is $10^9$, which fits safely inside a 32-bit signed `int`.