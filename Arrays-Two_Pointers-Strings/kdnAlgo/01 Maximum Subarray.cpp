#include <bits/stdc++.h>
using namespace std; 

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size(); 

        int currSubArrSum = nums[0]; 
        int maxSubArrSum = nums[0]; 

        for(int i = 1; i < n; i++) {
            currSubArrSum = max(nums[i], currSubArrSum + nums[i]); 
            maxSubArrSum = max(currSubArrSum, maxSubArrSum); 
        }

        return maxSubArrSum; 
    }
};