# LC 2: Add Two Numbers

## Pattern
**Dummy-Tail Construction + Elementary Addition with Carry**.

## Core Intuition
Both input linked lists store digits in **reverse order** (ones digit at the head), and the output must use the **same reverse-order format**:
* `2 -> 4 -> 3` represents $342$
* `5 -> 6 -> 4` represents $465$
* `7 -> 0 -> 8` represents $807$ (head is `7`, not `8`)

Because the heads are already aligned at the ones place, we can traverse both lists in a single pass from left to right:
1. Use a `dummy` node and a moving `tail` pointer (`tail = dummy`). On the first iteration, `tail->next = newNode` updates `dummy->next` directly because both pointers alias the same node in memory.
2. Loop with `while (l1 || l2 || carry)` so unequal list lengths and a leftover final carry are handled cleanly in one loop.
3. Substitute `0` whenever a list has already reached `nullptr`.

## Common Pitfalls (Debugging Notes)
* **Do not reverse the input lists:** They are already aligned at the ones place.
* **Always update `carry` unconditionally:** Computing `carry = totalVal / 10` on every iteration ensures `carry` resets to `0` when `totalVal < 10`.
* **Assign when advancing pointers:** Writing `rev_l1->next;` instead of `rev_l1 = rev_l1->next;` leaves the pointer stuck and triggers an infinite loop with **MLE** (from nonstop `new ListNode` allocations).

## C++ Implementation
```cpp
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(-1);
        ListNode* tail = &dummy;
        int carry = 0;

        while (l1 || l2 || carry) {
            int v1 = l1 ? l1->val : 0;
            int v2 = l2 ? l2->val : 0;

            int totalVal = v1 + v2 + carry;
            carry = totalVal / 10;
            tail->next = new ListNode(totalVal % 10);
            tail = tail->next;

            if (l1) l1 = l1->next;
            if (l2) l2 = l2->next;
        }

        return dummy.next;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(\max(M, N))$ — single pass over the longer list.
* **Space Complexity:** $\mathcal{O}(\max(M, N))$ for the output list ($\mathcal{O}(1)$ auxiliary space).

## Edge Cases
* **Unequal lengths:** E.g., `8 -> 9 -> 6 -> 4 -> 3 -> 1` + `5 -> 4 -> 6` $\rightarrow$ `3 -> 4 -> 3 -> 5 -> 3 -> 1`.
* **Final leftover carry:** E.g., `9 -> 9` + `1` $\rightarrow$ `0 -> 0 -> 1`.
* **Both lists are `0`:** Returns a single node `0`.