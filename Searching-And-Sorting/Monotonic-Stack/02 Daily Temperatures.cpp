#include<bits/stdc++.h>
using namespace std; 

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temps) {
        int n = temps.size(); 

        stack<int> st; 
        vector<int> res(n, 0);

        for(int i = n-1; i >= 0; i--) {
            while (!st.empty() && temps[i] >= temps[st.top()]) 
                st.pop(); 

            res[i] = st.empty() ? 0 : (st.top() - i); 
            st.push(i); 
        }

        return res; 
    }
};