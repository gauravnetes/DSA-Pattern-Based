#include <bits/stdc++.h>
using namespace std; 

// TC & SC: 
// Insert: O(1) 
// Remove: O(1)
// getRandom: O(1)
class RandomizedSet {
public:
    vector<int> vec; 
    unordered_map<int, int> mp; 

    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if(mp.find(val) != mp.end()) 
            return false; 

        vec.push_back(val); 
        mp[val] = vec.size() - 1; 
        return true; 
    }
    
    bool remove(int val) {
        if(mp.find(val) == mp.end()) 
            return false; 

        int idx = mp[val]; 
        int lastEl = vec.back(); 
        vec.back() = val; // put the val to be removed to the back 
        vec.pop_back(); 

        vec[idx] = lastEl; 
        mp[lastEl] = idx; 
        mp.erase(val); 

        return true; 
    }
    
    int getRandom() {
        int rIdx = rand() % vec.size(); 
        return vec[rIdx]; 
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */