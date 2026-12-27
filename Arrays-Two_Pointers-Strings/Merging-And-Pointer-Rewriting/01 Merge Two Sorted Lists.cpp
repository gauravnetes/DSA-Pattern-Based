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
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        if(!list1) 
            return list2; 
        if(!list2)
            return list1; 

        ListNode* resNode = new ListNode(-1); 

        if(list1->val < list2->val) {
            resNode = list1; 
            resNode->next = mergeTwoLists(list1->next, list2); 
        } else {
            resNode = list2; 
            resNode->next = mergeTwoLists(list1, list2->next); 
        }

        return resNode; 
    }
};

class Solution {
public:
    ListNode* resNode = new ListNode(-1); 
    ListNode* solve(ListNode* list1, ListNode* list2) {
        if(!list1) 
            return list2; 
        if(!list2)
            return list1; 

        ListNode* resNode = nullptr; // Local Variable: Private to each stack frame
        if(list1->val < list2->val) {
            resNode = list1; 
            resNode->next = solve(list1->next, list2); 
        } else {
            resNode = list2; 
            resNode->next = solve(list1, list2->next); 
        }
        return resNode; 
    }

    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        return solve(list1, list2); 
    }
};