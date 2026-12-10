#include <bits/stdc++.h>
using namespace std;


class SeatManager {
public:
    priority_queue<int, vector<int>, greater<int>> pq; 
    int seatMarker; 
    SeatManager(int n) {
        seatMarker = 1; 
    }
     
    // TC: O(mlogn), improved 
    int reserve() {
        if(!pq.empty()) {
            int seat = pq.top(); 
            pq.pop();
            return seat; 
        }
        int seat = seatMarker; 
        seatMarker++; 
        return seat; 
    }
    
    void unreserve(int seatNumber) {
        pq.push(seatNumber); // O(logn) 
    }
};

/**
 * Your SeatManager object will be instantiated and called as such:
 * SeatManager* obj = new SeatManager(n);
 * int param_1 = obj->reserve();
 * obj->unreserve(seatNumber);
 */


class SeatManager {
public:
    priority_queue<int, vector<int>, greater<int>> pq; 

    SeatManager(int n) {
        for(int i = 1; i <= n; i++) {
            pq.push(i); 
        }    
    }
    
    int reserve() {
        int seat = pq.top(); 
        pq.pop(); // pop the reserved seat, pq will only contain the unreserved seats, with the min-numbered seat at the top.  
        return seat; 
    }
    
    void unreserve(int seatNumber) {
        pq.push(seatNumber); 
    }
};

/**
 * Your SeatManager object will be instantiated and called as such:
 * SeatManager* obj = new SeatManager(n);
 * int param_1 = obj->reserve();
 * obj->unreserve(seatNumber);
 */


class SeatManager {
public:
    vector<int> arr; 
    SeatManager(int n) {
        arr.assign(n+1, -1); 
    }
    // O(m*n) 
    int reserve() {
        for(int i = 1; i < arr.size(); i++) {
            if(arr[i] == -1) {
                arr[i] = 1; 
                return i; 
            }
        }
        return -1; 
    }
    
    // O(1)
    void unreserve(int seatNumber) {
        arr[seatNumber] = -1; 
    }
};

/**
 * Your SeatManager object will be instantiated and called as such:
 * SeatManager* obj = new SeatManager(n);
 * int param_1 = obj->reserve();
 * obj->unreserve(seatNumber);
 */