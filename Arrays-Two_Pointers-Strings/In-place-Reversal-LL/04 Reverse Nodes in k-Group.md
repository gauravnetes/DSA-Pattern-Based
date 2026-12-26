# LC 25: Reverse Nodes in k-Group

## Pattern
**Group-by-Group Extraction, Reversal, and Stitching**.

## Core Intuition
Process the list one chunk of size $k$ at a time:
1. **`findKthNode(temp, k)`:** Walk $k - 1$ links forward from `temp` (since `temp` is already node $1$).
   * If `nullptr` is returned, fewer than $k$ nodes remain—connect `prevNode->next = temp` to preserve the leftover tail as-is and break.
2. **Isolate & Reverse:** Save `nextNode = kthNode->next`, cut the group (`kthNode->next = nullptr`), and reverse `[temp .. kthNode]`.
3. **Stitch:**
   * After reversal, `kthNode` is the **new head** of the group and `temp` is the **new tail**.
   * If this was the first group (`temp == head`), update `head = kthNode`; otherwise, link `prevNode->next = kthNode`.
   * Advance `prevNode = temp` (tail of current reversed group) and `temp = nextNode` (start of next group).

## Why `findKthNode` Subtracts `1`
`temp` starts on the 1st node of the group, so reaching the $k$-th node requires exactly $k - 1$ hops. Checking `while (temp && k > 0)` safely stops early and returns `nullptr` if the list runs out before $k$ nodes.

## C++ Implementation
```cpp
class Solution {
public:
    void reverseLL(ListNode* temp) {
        if (!temp || !temp->next)
            return;

        reverseLL(temp->next);
        temp->next->next = temp;
        temp->next = nullptr;
    }

    ListNode* findKthNode(ListNode* temp, int k) {
        k -= 1;
        while (temp && k > 0) {
            k--;
            temp = temp->next;
        }
        return temp;
    }

    ListNode* reverseKGroup(ListNode* head, int k) {
        if (!head || !head->next)
            return head;

        ListNode* temp = head;
        ListNode* nextNode = nullptr;
        ListNode* prevNode = nullptr;

        while (temp != nullptr) {
            ListNode* kthNode = findKthNode(temp, k);
            if (!kthNode) {
                if (prevNode)
                    prevNode->next = temp;
                break;
            }

            nextNode = kthNode->next;
            kthNode->next = nullptr;
            reverseLL(temp);

            if (temp == head) {
                head = kthNode;
            } else {
                prevNode->next = kthNode;
            }

            prevNode = temp;
            temp = nextNode;
        }

        return head;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(N)$ — each node is visited twice (once by `findKthNode`, once by `reverseLL`).
* **Space Complexity:** $\mathcal{O}(k)$ — due to recursive `reverseLL` call stack depth of $k$. *(Swapping `reverseLL` for the iterative reversal from LC 206 achieves strict $\mathcal{O}(1)$ extra space.)*

## Edge Cases
* **`k == 1`:** `findKthNode` takes $0$ hops and returns `temp`; list remains unchanged.
* **Leftover tail (`len % k != 0`):** `findKthNode` returns `nullptr`, attaching the remaining nodes without reversing them.