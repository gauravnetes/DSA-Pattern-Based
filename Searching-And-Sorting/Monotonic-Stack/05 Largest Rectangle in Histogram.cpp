#include<bits/stdc++.h>
using namespace std; 

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size(); 

        vector<int> psE(n, -1); 
        stack<int> st; 

        for(int i = 0; i < n; i++) {
            while(!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop(); 
            } 
            psE[i] = st.empty() ? -1 : st.top(); 
            st.push(i); 
        }

        vector<int> nsE(n, n); 
        st = stack<int>(); 

        for(int i = n-1; i >= 0; i--) {
            while(!st.empty() && heights[st.top()] >= heights[i]) {
                st.pop(); 
            } 
            nsE[i] = st.empty() ? n : st.top(); 
            st.push(i); 
        }

        int maxArea = 0; 
        for(int i = 0; i < n; i++) {
            int area = (nsE[i] - psE[i] - 1) * heights[i]; 
            maxArea = max(area, maxArea); 
        }

        return maxArea; 
    }
};