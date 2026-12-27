# LC 445: Add Two Numbers II

## Pattern
**Reverse-Add-Reverse** ($\mathcal{O}(1)$ auxiliary space) or **Two Stacks** (without modifying input lists).

## Core Intuition
Unlike LC 2, the digits here are stored in **forward order** (most significant digit at the head):
* `3 -> 4 -> 2` represents $342$
* `4 -> 6 -> 5` represents $465$
* `8 -> 0 -> 7` represents $807$ (head is `8`)

Because carries flow from right to left (least significant to most significant), we cannot add directly from the heads. There are two clean ways to align the ones digits:

### Approach 1: Reverse-Add-Reverse
1. Reverse both `l1` and `l2` (using the iterative 3-pointer reversal from LC 206).
2. Run the exact same `while (l1 || l2 || carry)` addition loop from **LC 2**.
3. Reverse the resulting sum list before returning so the most significant digit is back at the head.

### Approach 2: Two Stacks (No Input Mutation)
1. Push all node values of `l1` into `st1` and `l2` into `st2`.
2. Pop from both stacks while `(!st1.empty() || !st2.empty() || carry)`, adding digits and **head-inserting** each new node onto `head` (`newNode->next = head; head = newNode;`) so the output is built in forward order automatically.

## C++ Implementation

### 1. Reverse-Add-Reverse ($\mathcal{O}(1)$ Auxiliary Space)
```cpp
class Solution {
public:
    ListNode* reverseLL(ListNode* head) {
        ListNode* prev = nullptr;
        while (head) {
            ListNode* nextNode = head->next;
            head->next = prev;
            prev = head;
            head = nextNode;
        }
        return prev;
    }

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* rev1 = reverseLL(l1);
        ListNode* rev2 = reverseLL(l2);

        ListNode dummy(-1);
        ListNode* tail = &dummy;
        int carry = 0;

        while (rev1 || rev2 || carry) {
            int v1 = rev1 ? rev1->val : 0;
            int v2 = rev2 ? rev2->val : 0;

            int totalVal = v1 + v2 + carry;
            carry = totalVal / 10;
            tail->next = new ListNode(totalVal % 10);
            tail = tail->next;

            if (rev1) rev1 = rev1->next;
            if (rev2) rev2 = rev2->next;
        }

        return reverseLL(dummy.next);
    }
};
```

### 2. Two Stacks (Preserves Input Lists)
```cpp
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        stack<int> st1, st2;
        while (l1) { st1.push(l1->val); l1 = l1->next; }
        while (l2) { st2.push(l2->val); l2 = l2->next; }

        ListNode* head = nullptr;
        int carry = 0;

        while (!st1.empty() || !st2.empty() || carry) {
            int v1 = 0, v2 = 0;
            if (!st1.empty()) { v1 = st1.top(); st1.pop(); }
            if (!st2.empty()) { v2 = st2.top(); st2.pop(); }

            int totalVal = v1 + v2 + carry;
            carry = totalVal / 10;

            // Head-insertion builds the forward-order list directly
            ListNode* node = new ListNode(totalVal % 10);
            node->next = head;
            head = node;
        }

        return head;
    }
};
```

## Complexity Analysis
* **Time Complexity:** $\mathcal{O}(M + N)$ for both approaches.
* **Space Complexity:**
  * **Reverse-Add-Reverse:** $\mathcal{O}(1)$ auxiliary space ($\mathcal{O}(\max(M, N))$ for the output list).
  * **Two Stacks:** $\mathcal{O}(M + N)$ auxiliary space for the two stacks.

## Key Difference vs. LC 2
* **LC 2:** Digits are already reversed $\rightarrow$ add directly, return `dummy.next`.
* **LC 445:** Digits are in forward order $\rightarrow$ reverse inputs + reverse output (or use two stacks + head-insertion).