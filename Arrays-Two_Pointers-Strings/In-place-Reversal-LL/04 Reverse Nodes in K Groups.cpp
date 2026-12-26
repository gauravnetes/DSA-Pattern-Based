#include <bits/stdc++.h>
using namespace std; 

struct ListNode
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    void reverseLL(ListNode* temp) {
        if(!temp || !temp->next) 
            return; 

        reverseLL(temp->next); 
        temp->next->next = temp; 
        temp->next = nullptr; 
    }

    ListNode* findKthNode(ListNode* temp, int k) {
        k -= 1; // already standing on 1th node
        // counting k nodes mean crossing k-1 links 
        while(temp && k > 0) {
            k--; 
            temp = temp->next; 
        }
        return temp; 
    }

    ListNode* reverseKGroup(ListNode* head, int k) {
        if(!head || !head->next) 
            return head; 

        ListNode* temp = head; 
        ListNode* nextNode = nullptr; 
        ListNode* prevNode = nullptr; 

        while(temp != nullptr) {
            ListNode* kthNode = findKthNode(temp, k); 
            if(!kthNode) {
                if(prevNode)
                    prevNode->next = temp; 
                break; 
            }

            nextNode = kthNode->next; 
            kthNode->next = nullptr; 

            reverseLL(temp); 
            
            if(temp == head) {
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