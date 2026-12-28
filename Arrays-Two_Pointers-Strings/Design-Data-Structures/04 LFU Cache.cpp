#include <bits/stdc++.h>
using namespace std; 

class LFUCache {
public:
    int cap; 
    int size; 

    unordered_map<int, list<vector<int>>::iterator> mp; // {key, Address}
    map<int, list<vector<int>>> freq; // {counter, {key, val, counter}}
    LFUCache(int capacity) {
        cap = capacity; 
        size = 0;     
    }

    void makeMostFrequentlyUsed(int key) {
        auto &vec = *(mp[key]); 
        int val = vec[1]; 
        int f = vec[2]; // counter 

        freq[f].erase(mp[key]); // delete the node directly with address info, Address stored in map 
        if(freq[f].empty()) 
            freq.erase(f); 

        f++; // update freq for this entry as this is used 
        freq[f].push_front({key, val, f}); 

        mp[key] = freq[f].begin(); // update the new address in the map 
    }
    
    int get(int key) {
        if(mp.find(key) == mp.end()) 
            return -1; 

        auto vec = *(mp[key]); // {key, val, counter} 
        int val = vec[1]; 

        makeMostFrequentlyUsed(key); 

        return val; 
    }
    
    void put(int key, int val) {
        if(cap == 0)
            return; 

        if(mp.find(key) != mp.end()) { // if already present, update val 
            auto &vec = *(mp[key]); 
            vec[1] = val; 
            makeMostFrequentlyUsed(key); 
        } else if(size < cap) { // not present, new entry 
            size++; 
            // fresh entry
            freq[1].push_front(vector<int>({key, val, 1})); 
            mp[key] = freq[1].begin();
        } else { // no capacity, time to remove LFU, or LRU (tie-breaker)
            auto &_list = freq.begin()->second; // dll, take as reference
            int keyToDel = _list.back()[0]; 
            _list.pop_back(); 

            if(_list.empty()) 
                freq.erase(freq.begin()->first); // mp.erse(key)

            freq[1].push_front({key, val, 1}); 

            mp.erase(keyToDel); 
            mp[key] = freq[1].begin(); 
        }
    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */