#include<bits/stdc++.h>
using namespace std; 


class StockSpanner {
public:
    int counter = 0; 
    stack<pair<int, int>> st; 

    StockSpanner() {
        
    }
    
    int next(int price) {
        while(!st.empty() && st.top().first <= price) 
            st.pop(); 

        int span = counter - (st.empty() ? -1 : st.top().second); 
        st.push({price, counter}); 
        counter++; 
        return span; 
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */

class StockSpanner {
public:
    int counter = 0; 
    stack<pair<int, int>> st; 
    
    StockSpanner() {
        
    }
    
    int next(int price) {
        while(!st.empty() && st.top().first <= price) 
            st.pop(); 

        int span = st.empty() ? (counter+1) : counter - st.top().second; 
        st.push({price, counter}); 
        counter++; 
        return span; 
    }
};

/**
 * Your StockSpanner object will be instantiated and called as such:
 * StockSpanner* obj = new StockSpanner();
 * int param_1 = obj->next(price);
 */