#include <bits/stdc++.h>
using namespace std; 

// Kadane's Algo (Non-Intutive) 
// TC: O(N) 
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size(); 
        if(n == 1) return nums[0]; 

        int currMin = 1, currMax = 1; 
        int maxProd = INT_MIN; 

        for(int i = 0; i < n; i++) {
            if(nums[i] < 0) 
                swap(currMax, currMin); 

            currMax = max(nums[i], nums[i] * currMax); 
            currMin = min(nums[i], nums[i] * currMin); 
            
            maxProd = max(maxProd, max(currMax, currMin)); 
        }

        return maxProd;  
    }
};

// Observational + Intuitive 
// One Pass PrefixMax + SuffixMax Computation 
// TC: O(N) 
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size(); 
        if(n == 1) return nums[0]; 

        int prefixMax = 1, suffixMax = 1; 
        int maxProd = INT_MIN; 
        for(int i = 0; i < n; i++) {
            if(prefixMax == 0) prefixMax = 1; 
            if(suffixMax == 0) suffixMax = 1; 

            prefixMax *= nums[i]; 
            suffixMax *= nums[n-i-1]; 
            
            maxProd = max(maxProd, max(prefixMax, suffixMax)); 
        }

        return maxProd;  
    }
};

// Observational + Intuitive 
// TC: O(2N) 
// SC: O(1)
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size(); 
        if(n == 1) return nums[0]; 
        
        int prefixMax = 1; 
        int maxProd = INT_MIN; 
        for(int i = 0; i < n; i++) {
            if(nums[i] == 0) {
                prefixMax = 1; 
                continue; 
            }

            prefixMax *= nums[i]; 
            maxProd = max(prefixMax, maxProd); 
        }

        int suffixMax = 1;
        for(int i = n-1; i >= 0; i--) {
            if(nums[i] == 0) {
                suffixMax = 1; 
                continue; 
            }

            suffixMax *= nums[i]; 
            maxProd = max(suffixMax, maxProd); 
        } 

        return max(maxProd, 0); 
    }
};