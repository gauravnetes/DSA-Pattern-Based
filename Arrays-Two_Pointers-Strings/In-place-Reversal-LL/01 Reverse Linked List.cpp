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

// Iterative
// TC: O(N) SC: O(1)
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prevNode = nullptr; 

        while(head) {
            ListNode* nextNode = head->next; 
            head->next = prevNode; 
            prevNode = head; 
            head = nextNode; 
        } 

        return prevNode; 
    }
};

// Recursive
// TC: O(M+N) SC: O(1) [Ignoring recursive stack space]
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        if(!head || !head->next) 
            return head; 
        
        ListNode* lastNode = reverseList(head->next); 
        head->next->next = head; 
        head->next = nullptr; 
        return lastNode; 
    }
};