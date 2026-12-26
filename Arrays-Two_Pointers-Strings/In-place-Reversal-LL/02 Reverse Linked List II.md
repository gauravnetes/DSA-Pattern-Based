# LC 92: Reverse Linked List II

## Pattern
**Dummy Node + Head-Insertion (In-Place Sublist Reversal)**.

## Core Intuition
Instead of detaching the `[left, right]` sublist, reversing it, and reattaching it, we use **head-insertion**:
1. Attach a `dummyNode` before `head` so `left == 1` is handled identically to any other position.
2. Walk `prev` to the node immediately **before** position `left` (`left - 1` steps).
3. Pin `curr` to the first node of the sublist (`prev->next`). `curr` never moves forward manually—instead, in each of the `right - left` iterations, we pluck `curr->next` out of the list and move it right after `prev`.

## Step-by-Step Pointer Trace
Example: `1 -> 2 -> 3 -> 4 -> 5`, `left = 2`, `right = 4` (`right - left = 2` iterations)
* **Setup:** `prev = 1`, `curr = 2`
* **Iteration 1 (move `3` after `prev`):** `1 -> 3 -> 2 -> 4 -> 5` (`curr` is still `2`)
* **Iteration 2 (move `4` after `prev`):** `1 -> 4 -> 3 -> 2 -> 5` (`curr` is still `2`)
* **Return:** `dummyNode->next` (`1`)

## C++ Implementation
```cpp
class Solution {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        if (!head || !head->next)
            return head;

        ListNode* dummyNode = new ListNode(-1);
        dummyNode->next = head;

        ListNode* prev = dummyNode;
        for (int i = 1; i < left; i++) {
            prev = prev->next;
        }

        ListNode* curr = prev->next;
        for (int i = 1; i <= (right - left); i++) {
            ListNode* temp = prev->next;      // Current front of reversed sublist
            prev->next = curr->next;          // Move curr->next to front
            curr->next = curr->next->next;    // Bypass the moved node
            prev->next->next = temp;          // Link moved node to old front
        }

        return dummyNode->next;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(N)$ — single pass up to position `right`.
* **Space Complexity:** $\mathcal{O}(1)$ — only a constant number of pointers (plus one dummy node).

## Edge Cases
* **`left == right`:** Inner loop runs $0$ times; list stays unchanged.
* **`left == 1`:** `prev` stays on `dummyNode`, seamlessly updating the true head of the list.
* **Memory note:** In production C++, you can use a stack-allocated `ListNode dummy(-1, head);` and return `dummy.next` to avoid leaking `dummyNode`.