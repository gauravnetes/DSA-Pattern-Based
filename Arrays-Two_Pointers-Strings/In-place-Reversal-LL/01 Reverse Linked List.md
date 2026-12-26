# LC 206: Reverse Linked List

## Pattern
**Iterative 3-Pointer Reversal** (in-place link flipping).

## Core Intuition
At every node `head`, we need to flip its `.next` arrow to point backward to `prevNode`. Because overwriting `head->next` would sever our link to the rest of the list, we save `head->next` in `nextNode` first, flip the pointer, and slide both `prevNode` and `head` one step forward.

When `head` reaches `nullptr`, `prevNode` is sitting on the last node of the original list—which is the **new head**.

## Pointer State Transition
For `1 -> 2 -> 3 -> nullptr`:
1. **Start:** `prevNode = nullptr`, `head = 1`
2. **Step 1:** `nullptr <- 1` | `prevNode = 1`, `head = 2`
3. **Step 2:** `nullptr <- 1 <- 2` | `prevNode = 2`, `head = 3`
4. **Step 3:** `nullptr <- 1 <- 2 <- 3` | `prevNode = 3`, `head = nullptr`
5. **Return:** `prevNode` (`3`)

## C++ Implementation
```cpp
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prevNode = nullptr;

        while (head) {
            ListNode* nextNode = head->next; // Save remaining list
            head->next = prevNode;           // Reverse the arrow
            prevNode = head;                 // Advance prevNode
            head = nextNode;                 // Advance head
        }

        return prevNode; // New head of the reversed list
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(N)$ — visits each node exactly once.
* **Space Complexity:** $\mathcal{O}(1)$ — reverses links in-place using three pointers.

## Edge Cases
* **Empty list (`head == nullptr`):** Loop never runs, returns `nullptr`.
* **Single node (`1 -> nullptr`):** Loop runs once, returns `1`.