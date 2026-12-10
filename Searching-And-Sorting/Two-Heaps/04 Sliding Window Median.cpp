#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size(); 
        multiset<int, greater<int>> left; // stores smaller half in descending order, *left.begin() is max of lower half
        multiset<int> right; // stores larger half in asc order, *right.begin() is min of upper half

        // for Even K: left.size() == right.size() 
        // for Odd K: left.size() == right.size() + 1 

        vector<double> res; 
        res.reserve(n - k + 1); 

        // Insert nums[i]: Push into left if left is empty or nums[i] is less than or equal to *left.begin(); otherwise push into right. 

        // Erase nums[i - k] (when i is at least k): Locate the outgoing element in left or right and erase a single copy by iterator.


        auto rebalance = [&]() {
            while(left.size() < right.size()) {
                left.insert(*right.begin()); 
                right.erase(right.begin()); 
            }
            while(left.size() > right.size() + 1) {
                right.insert(*left.begin()); 
                left.erase(left.begin()); 
            }  

        }; 

        for(int i = 0; i < n; i++) {
            if(left.empty() || nums[i] <= *left.begin()) 
                left.insert(nums[i]); 
            else 
                right.insert(nums[i]); 

            if(i >= k) {
                int outNum = nums[i-k]; 
                if(outNum <= *left.begin()) {
                    left.erase(left.find(outNum)); 
                } else {
                    right.erase(right.find(outNum)); 
                }
            }

            rebalance(); 

            // window size = k fully formed, compute median 
            if(i >= k-1) {
                if(k % 2 == 1) { // odd 
                    double median = (double) *left.begin(); 
                    res.push_back(median); 
                } else {
                    double median = ((double) *left.begin() + (double) *right.begin()) / 2; 
                    res.push_back(median); 
                }
            }
        }
        return res; 
    }
};