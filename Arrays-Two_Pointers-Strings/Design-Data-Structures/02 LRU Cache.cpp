#include <bits/stdc++.h>
using namespace std; 


// TC: O(1) -> Mapping directly to the correct Address. erase() in DLL takes O(1)  
// SC: O(2 * Capacity) -> Map + DLL 2 Data Structures 
class LRUCache {
public:
    list<int> dll; // key 
    unordered_map<int, pair<list<int>::iterator, int>> mp; // {key, {Address, val}}

    int n; 

    LRUCache(int capacity) {
        n = capacity; 
    }

    void makeRecentlyUsed(int key) {
        dll.erase(mp[key].first); // for erasing in DLL, we need to provide the Address, .erase() in DLL takes O(1)
        dll.push_front(key); // for pushing we can provide the val / key 
        mp[key].first = dll.begin(); // update to the new address
    }

    int get(int key) {
        if(mp.find(key) == mp.end())
            return -1; 

        makeRecentlyUsed(key); 
        return mp[key].second; // val
    }
    
    void put(int key, int value) {
        if(mp.find(key) != mp.end()) { // already present in map 
            mp[key].second = value; 
            makeRecentlyUsed(key); 
        } else { // not present in map 
            dll.push_front(key); 
            mp[key] = {dll.begin(), value}; 
            n--; // pushing another new entry to the map 
        }

        if(n < 0) { // evict the extra elements from the dll and map
            mp.erase(dll.back()); // erase from the back, contains the LRU entries 
            dll.pop_back(); 
            n++; 
        }
    }
};


// TC: O(N^2) -> vector iteration to find the key + .clear() function's els shifting overhead 
// SC: O(Capacity) -> vector space 
class LRUCache {
public:
    vector<pair<int, int>> cache; 
    int n; 
    LRUCache(int capacity) {
        n = capacity; 
    }
    
    int get(int key) {
        for(int i = 0; i < cache.size(); i++) {
            if(cache[i].first == key) {
                int val = cache[i].second; 
                pair<int, int> temp = cache[i]; 
                cache.erase(cache.begin() + i); 
                cache.push_back(temp); 

                return val; 
            } 
        }

        return -1; 
    }
    
    void put(int key, int value) {
        for(int i = 0; i < cache.size(); i++) {
            if(cache[i].first == key) {
                cache.erase(cache.begin() + i); 
                cache.push_back({key, value}); 
                return; 
            } 
        }

        if(cache.size() >= n) {
            cache.erase(cache.begin()); 
        }

        cache.push_back({key, value}); 
    }
};
