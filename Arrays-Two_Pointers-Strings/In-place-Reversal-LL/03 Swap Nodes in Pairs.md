# LC 24: Swap Nodes in Pairs

## Pattern
**Recursive Pairwise Rewiring** (divide into `[first 2 nodes] + [rest of list]`).

## Core Intuition
For any pair starting at `head` and `temp = head->next`:
1. Recursively solve the rest of the list starting at `head->next->next`, which returns the new head of the swapped remainder.
2. Point `head->next` (now the **second** node of the pair) to that swapped remainder.
3. Point `temp->next` (now the **first** node of the pair) back to `head`.
4. Return `temp` as the new head of this sub-list.

## Visual Trace
For `1 -> 2 -> 3 -> 4`:
1. `swapPairs(1)`: `temp = 2`, calls `swapPairs(3)`.
2. `swapPairs(3)`: `temp = 4`, calls `swapPairs(nullptr)` $\rightarrow$ returns `nullptr`.
3. `swapPairs(3)` wires `3 -> nullptr` and `4 -> 3`, returns `4`.
4. `swapPairs(1)` wires `1 -> 4` and `2 -> 1`, returns `2`.
5. **Final List:** `2 -> 1 -> 4 -> 3`.

## C++ Implementation
```cpp
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        if (!head || !head->next)
            return head;

        ListNode* temp = head->next;
        head->next = swapPairs(head->next->next);
        temp->next = head;
        return temp;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(N)$ — each node is visited once.
* **Space Complexity:** $\mathcal{O}(N)$ — recursion call stack depth is $\frac{N}{2}$. *(An iterative dummy-node version reduces space to $\mathcal{O}(1)$.)*

## Edge Cases
* **Empty list (`nullptr`):** Base case returns `nullptr`.
* **Odd number of nodes (`1 -> 2 -> 3`):** Last node `3` hits `!head->next` and stays untouched at the end (`2 -> 1 -> 3`).