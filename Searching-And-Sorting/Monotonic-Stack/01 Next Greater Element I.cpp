#include<bits/stdc++.h>
using namespace std; 

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        int n1 = nums1.size(); 
        int n2 = nums2.size(); 

        unordered_map<int, int> mp; // el of nums2 -> ngE

        stack<int> st; 
        for(int i = n2-1; i >= 0; i--) {
            while(!st.empty() && nums2[st.top()] < nums2[i]) {
                st.pop(); 
            }
            mp[nums2[i]] = st.empty() ? -1 : nums2[st.top()]; 
            st.push(i); 
        }
        
        for(int i = 0; i < n1; i++) {
            nums1[i] = mp[nums1[i]]; 
        }

        return nums1; 
    }
};