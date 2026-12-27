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
    ListNode* reverseLL(ListNode* head) {
        ListNode* prevNode = nullptr; 
        while(head) {
            ListNode* nextNode = head->next; 
            head->next = prevNode; 
            prevNode = head; 
            head = nextNode; 
        }
        return prevNode; 
    }

    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* rev_l1 = reverseLL(l1); 
        ListNode* rev_l2 = reverseLL(l2); 

        int carry = 0; 
        ListNode* dummy = new ListNode(-1); 
        ListNode* tail = dummy; 

        while(rev_l1 || rev_l2 || carry) {
            int val1 = rev_l1 ? rev_l1->val : 0; 
            int val2 = rev_l2 ? rev_l2->val : 0; 

            int totalVal = val1 + val2 + carry; 
            carry = totalVal / 10; 
            tail->next = new ListNode(totalVal % 10);
            tail = tail->next; 

            if(rev_l1) rev_l1 = rev_l1->next; 
            if(rev_l2) rev_l2 = rev_l2->next; 
        }

        return reverseLL(dummy->next); 
    }
};