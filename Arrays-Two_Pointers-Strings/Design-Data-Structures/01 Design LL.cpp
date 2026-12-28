#include <bits/stdc++.h>
using namespace std; 

struct Node {
    int val;
    Node* next;
    Node* prev;
    Node(int x, Node* p = nullptr, Node* n = nullptr): val(x), prev(p), next(n) {}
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
        }
    }
};

/**
 * Your MyLinkedList object will be instantiated and called as such:
 * MyLinkedList* obj = new MyLinkedList();
 * int param_1 = obj->get(index);
 * obj->addAtHead(val);
 * obj->addAtTail(val);
 * obj->addAtIndex(index,val);
 * obj->deleteAtIndex(index);
 */