#include <bits/stdc++.h>
using namespace std; 

class Solution {
public: 
    int n; 
    int kdnAlgoMax(vector<int> &nums) {
        int currSubArrSum = nums[0]; 
        int maxSubArrSum = nums[0]; 

        for(int i = 1; i < n; i++) {
            currSubArrSum = max(nums[i], currSubArrSum + nums[i]);  
            maxSubArrSum = max(currSubArrSum, maxSubArrSum); 
        }

        return maxSubArrSum; 
    }

    int kdnAlgoMin(vector<int> &nums) {
        int currSubArrSum = nums[0]; 
        int minSubArrSum = nums[0]; 

        for(int i = 1; i < n; i++) {
            currSubArrSum = min(nums[i], currSubArrSum + nums[i]);  
            minSubArrSum = min(currSubArrSum, minSubArrSum); 
        }

        return minSubArrSum; 
    }
    
    int maxAbsoluteSum(vector<int>& nums) {
        n = nums.size(); 
        int maxSubArrSum = kdnAlgoMax(nums); 
        int minSubArrSum = kdnAlgoMin(nums); 

        return max(abs(maxSubArrSum), abs(minSubArrSum)); 
    }
};