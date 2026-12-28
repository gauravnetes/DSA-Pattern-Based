# LC 707: Design Linked List

## Pattern
**Doubly Linked List with Sentinel (Dummy) Head & Tail Nodes** (`left` and `right`).

## Core Intuition
Using two permanent boundary nodes (`left <-> right`) eliminates every special case for inserting into an empty list, deleting the only node, or updating `head`/`tail` pointers:
* Every real node is guaranteed to have a valid `prev` and `next` pointer.
* **`addAtHead(val)`:** Always inserts directly between `left` and `left->next` in $\mathcal{O}(1)$ time.
* **`addAtTail(val)`:** Always inserts directly between `right->prev` and `right` in $\mathcal{O}(1)$ time.
* **Traversal (`get`, `addAtIndex`, `deleteAtIndex`):** Start at `curr = left->next` (index `0`) and walk `index` steps forward.
  * **`get` & `deleteAtIndex`:** Require `curr && curr != right && index == 0` because `right` is a sentinel, not a real element.
  * **`addAtIndex`:** Only requires `curr && index == 0` because landing on `curr == right` means `index == length`, which validly appends the new node right before `right` (at the tail).

## Pointer Rewiring Visual
Inserting `newNode` between `prevNode` and `nextNode`:
```text
Before:  prevNode <----------------> nextNode
After:   prevNode <---> newNode <---> nextNode
```
Deleting `curr` between `prevNode` and `nextNode`:
```text
Before:  prevNode <---> curr <---> nextNode
After:   prevNode <--------------> nextNode
```

## C++ Implementation
```cpp
struct Node {
    int val;
    Node* next;
    Node* prev;
    Node(int x, Node* p = nullptr, Node* n = nullptr) : val(x), prev(p), next(n) {}
};

class MyLinkedList {
private:
    Node* left;
    Node* right;

public:
    MyLinkedList() {
        left = new Node(0);
        right = new Node(0);
        left->next = right;
        right->prev = left;
    }

    int get(int index) {
        Node* curr = left->next;
        while (curr && index > 0) {
            curr = curr->next;
            index--;
        }

        if (curr && curr != right && index == 0)
            return curr->val;
        return -1;
    }

    void addAtHead(int val) {
        Node* newNode = new Node(val);
        Node* nextNode = left->next;
        Node* prevNode = left;

        prevNode->next = newNode;
        nextNode->prev = newNode;
        newNode->next = nextNode;
        newNode->prev = prevNode;
    }

    void addAtTail(int val) {
        Node* newNode = new Node(val);
        Node* nextNode = right;
        Node* prevNode = right->prev;

        prevNode->next = newNode;
        nextNode->prev = newNode;
        newNode->next = nextNode;
        newNode->prev = prevNode;
    }

    void addAtIndex(int index, int val) {
        Node* curr = left->next;
        while (curr && index > 0) {
            curr = curr->next;
            index--;
        }

        if (curr && index == 0) {
            Node* newNode = new Node(val);
            Node* nextNode = curr;
            Node* prevNode = curr->prev;

            prevNode->next = newNode;
            nextNode->prev = newNode;
            newNode->next = nextNode;
            newNode->prev = prevNode;
        }
    }

    void deleteAtIndex(int index) {
        Node* curr = left->next;
        while (curr && index > 0) {
            curr = curr->next;
            index--;
        }

        if (curr && curr != right && index == 0) {
            Node* nextNode = curr->next;
            Node* prevNode = curr->prev;

            prevNode->next = nextNode;
            nextNode->prev = prevNode;
            delete curr; // Free memory to avoid leaks
        }
    }
};
```

## Complexity Analysis
| Operation | Time Complexity | Space Complexity |
| :--- | :---: | :---: |
| `MyLinkedList()` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| `addAtHead(val)` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| `addAtTail(val)` | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| `get(index)` | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ |
| `addAtIndex(index, val)` | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ |
| `deleteAtIndex(index)` | $\mathcal{O}(N)$ | $\mathcal{O}(1)$ |

* **Overall Space:** $\mathcal{O}(N)$ for $N$ stored nodes.

## Edge Cases & Notes
* **Empty list (`left->next == right`):** `get(0)` and `deleteAtIndex(0)` see `curr == right` and safely do nothing / return `-1`; `addAtIndex(0, val)` inserts cleanly between `left` and `right`.
* **Out-of-bounds `index` (e.g., `index > length`):** `curr` walks past `right` to `nullptr`, exiting the loop safely so no invalid insertion/deletion occurs.
* **Memory management:** Adding `delete curr;` inside `deleteAtIndex` prevents heap memory leaks in C++.