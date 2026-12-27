#include <bits/stdc++.h>
using namespace std; 

class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};

// TC: O(N)
// SC: O(1)
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if(!head) 
            return nullptr; 

        // placing the new nodes in between 
        Node* curr = head; 
        while(curr) {
            Node* currNext = curr->next; 
            curr->next = new Node(curr->val); 
            curr->next->next = currNext; 
            curr = currNext; 
        }

        // deep-copying the random pointers 
        curr = head; 
        while(curr && curr->next) {
            if(!curr->random) {
                curr->next->random = nullptr; 
            } else {
                curr->next->random = curr->random->next; 
            }
            curr = curr->next->next; 
        }

        // segregating both LLs 
        Node* newHead = head->next; 
        Node* newCurr = newHead;  
        curr = head; 

        while(curr && newCurr) {
            curr->next = (!curr->next ? nullptr : curr->next->next); 
            newCurr->next = (!newCurr->next ? nullptr : newCurr->next->next); 

            curr = curr->next; 
            newCurr = newCurr->next; 
        }

        return newHead; 
    }
};


// TC: O(N)
// SC: O(N) (using unordered_map)
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if(!head) 
            return nullptr; 

        Node* curr = head; 
        Node* prev = nullptr;  

        Node* newHead = nullptr; 
        unordered_map<Node*, Node*> mp; // currNode, newCorrespondingNode

        while(curr) {
            Node* newNode = new Node(curr->val); 
            mp[curr] = newNode; 

            if(newHead == nullptr) {
                newHead = newNode; 
                prev = newHead; 
            } else {
                prev->next = newNode; 
                prev = prev->next; 
            }

            curr = curr->next;  
        }

        // filling the random pointers
        curr = head;  
        Node* newCurr = newHead; 

        while(curr) {
            if(!curr->random) 
                newCurr->random = nullptr; 
            else {
                newCurr->random = mp[curr->random]; 
            }
            curr = curr->next; 
            newCurr = newCurr->next; 
        }

        return newHead; 
    }
};