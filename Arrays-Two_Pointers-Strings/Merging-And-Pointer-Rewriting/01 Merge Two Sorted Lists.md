# LC 21: Merge Two Sorted Lists

## Pattern
**Recursive Divide-and-Conquer Merging** (or **Iterative Dummy-Node Two Pointers**).

## Core Intuition
At any step, compare the heads of `list1` and `list2`:
1. The smaller node is guaranteed to be the **head** of the merged list for this subproblem.
2. Its `.next` pointer should point to the result of recursively merging the **remaining** nodes (`list1->next` with `list2`, or `list1` with `list2->next`).
3. Once either list becomes `nullptr`, return the other list directly—all of its remaining nodes are already sorted.

## Common Recursive Pitfalls (Debugging Notes)
* **Base cases must live inside the recursive function:** Checking `if (!list1)` and `if (!list2)` only in an outer wrapper function causes a **Runtime Error (null-pointer dereference)** as soon as one list runs out during recursion.
* **Keep `resNode` local, never class-level:** A class member variable is shared across all recursive call frames. Deeper calls overwrite `resNode` before outer calls resume, causing self-loops (`node->next = node`) and losing the true head.
* **Avoid unnecessary dummy allocation:** Initializing `ListNode* resNode = new ListNode(-1)` and immediately reassigning `resNode = list1` leaks the allocated node. Use `nullptr` or return `list1` / `list2` directly.

## C++ Implementation

### 1. Recursive Approach
```cpp
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if (!list1) return list2;
        if (!list2) return list1;

        if (list1->val < list2->val) {
            list1->next = mergeTwoLists(list1->next, list2);
            return list1;
        } else {
            list2->next = mergeTwoLists(list1, list2->next);
            return list2;
        }
    }
};
```

### 2. Iterative Approach ($\mathcal{O}(1)$ Space)
```cpp
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy(-1);
        ListNode* tail = &dummy;

        while (list1 && list2) {
            if (list1->val < list2->val) {
                tail->next = list1;
                list1 = list1->next;
            } else {
                tail->next = list2;
                list2 = list2->next;
            }
            tail = tail->next;
        }

        tail->next = list1 ? list1 : list2;
        return dummy.next;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(M + N)$ — each node in both lists is visited exactly once.
* **Space Complexity:**
  * **Recursive:** $\mathcal{O}(M + N)$ — call stack frames up to the combined length of both lists.
  * **Iterative:** $\mathcal{O}(1)$ — only a constant number of pointers.

## Edge Cases
* **Both lists empty (`nullptr, nullptr`):** Returns `nullptr`.
* **One list empty:** Immediately returns the non-empty list without traversing it.
* **Duplicate values (`list1->val == list2->val`):** Handled cleanly by the `else` branch, preserving all duplicates in sorted order.