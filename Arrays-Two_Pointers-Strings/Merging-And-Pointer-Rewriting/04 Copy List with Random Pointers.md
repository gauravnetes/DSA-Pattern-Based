# LC 138: Copy List with Random Pointer

## Pattern
**Hash Map Node Mapping** ($\mathcal{O}(N)$ auxiliary space) vs. **In-Place Node Interweaving** ($\mathcal{O}(1)$ auxiliary space).

## Core Intuition
A simple single-pass copy fails because `curr->random` might point to a node further down the list that hasn't been created yet. Both approaches solve this by separating **node creation** from **random-pointer wiring**:

### Approach 1: Hash Map (`Original Node* -> Copied Node*`)
1. **Pass 1 (Clone & Link `next`):** Traverse the original list, create a brand-new `Node(curr->val)` for each node, stitch the new list's `next` pointers, and record `mp[curr] = newNode`.
2. **Pass 2 (Wire `random`):** Walk both lists in tandem. For every node where `curr->random` is non-null, look up its corresponding clone in $\mathcal{O}(1)$ time via `mp[curr->random]`.

### Approach 2: In-Place Interweaving (No Hash Map)
Instead of storing the `original -> clone` mapping in a hash map, store each clone **directly after** its original node in the list:
1. **Pass 1 (Interweave):** Transform `A -> B -> C` into `A -> A' -> B -> B' -> C -> C'`.
2. **Pass 2 (Wire `random`):** Because every original node `X` has its clone sitting at `X->next`, if `curr->random` points to `Y`, then `curr->next->random` simply points to `Y->next` (`curr->random->next`).
3. **Pass 3 (Segregate):** Detach the interleaved list back into the original list (`A -> B -> C`) and the deep copy (`A' -> B' -> C'`).

## C++ Implementations

### 1. Hash Map Approach ($\mathcal{O}(N)$ Auxiliary Space)
```cpp
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head)
            return nullptr;

        Node* curr = head;
        Node* prev = nullptr;
        Node* newHead = nullptr;
        unordered_map<Node*, Node*> mp; // originalNode -> copiedNode

        // Pass 1: Clone nodes, wire next pointers, and populate map
        while (curr) {
            Node* newNode = new Node(curr->val);
            mp[curr] = newNode;

            if (newHead == nullptr) {
                newHead = newNode;
                prev = newHead;
            } else {
                prev->next = newNode;
                prev = prev->next;
            }

            curr = curr->next;
        }

        // Pass 2: Wire random pointers using the map
        curr = head;
        Node* newCurr = newHead;

        while (curr) {
            if (!curr->random)
                newCurr->random = nullptr;
            else
                newCurr->random = mp[curr->random];

            curr = curr->next;
            newCurr = newCurr->next;
        }

        return newHead;
    }
};
```

### 2. In-Place Interweaving Approach ($\mathcal{O}(1)$ Auxiliary Space)
```cpp
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head)
            return nullptr;

        // Pass 1: Place copied nodes immediately after each original node
        Node* curr = head;
        while (curr) {
            Node* currNext = curr->next;
            curr->next = new Node(curr->val);
            curr->next->next = currNext;
            curr = currNext;
        }

        // Pass 2: Deep-copy the random pointers
        curr = head;
        while (curr && curr->next) {
            if (!curr->random) {
                curr->next->random = nullptr;
            } else {
                curr->next->random = curr->random->next;
            }
            curr = curr->next->next;
        }

        // Pass 3: Segregate original and copied linked lists
        Node* newHead = head->next;
        Node* newCurr = newHead;
        curr = head;

        while (curr && newCurr) {
            curr->next = (!curr->next ? nullptr : curr->next->next);
            newCurr->next = (!newCurr->next ? nullptr : newCurr->next->next);

            curr = curr->next;
            newCurr = newCurr->next;
        }

        return newHead;
    }
};
```

## Complexity Analysis

| Approach | Time Complexity | Auxiliary Space | Modifies Original List? |
| :--- | :--- | :--- | :--- |
| **Hash Map** | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ | No |
| **In-Place Interweaving** | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ | Temporarily (restored in Pass 3) |

*(Note: Both approaches allocate $\mathcal{O}(N)$ space for the returned deep-copied list itself.)*

## Edge Cases
* **Empty list (`head == nullptr`):** Guarded at the start, returns `nullptr`.
* **Self-referencing `random` (`X->random == X`):**
  * Hash Map: `mp[X]` returns `X'`, so `X'->random = X'`.
  * Interweaving: `X->random->next` is `X->next`, which is `X'`, so `X'->random = X'`.
* **All `random` pointers `nullptr`:** Handled safely by the `!curr->random` checks without dereferencing null.