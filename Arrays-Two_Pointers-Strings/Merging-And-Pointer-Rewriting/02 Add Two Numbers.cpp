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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int carry = 0; 
        ListNode* dummy = new ListNode(-1); 
        ListNode* tail = dummy; 

        while(l1 || l2 || carry) {
            int val1 = l1 ? l1->val : 0; 
            int val2 = l2 ? l2->val : 0; 

            int totalVal = val1 + val2 + carry; 
            carry = totalVal / 10; 
            tail->next = new ListNode(totalVal % 10); 
            tail = tail->next; 

            if(l1) l1 = l1->next; 
            if(l2) l2 = l2->next;
        } 

        return dummy->next; // points to the new head
    }
};