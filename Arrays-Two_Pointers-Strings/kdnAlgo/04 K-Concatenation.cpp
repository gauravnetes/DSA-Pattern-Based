#include <bits/stdc++.h>
using namespace std; 


// TC: O(2*N) -> 2 copies 
// SC: O(1) 
class Solution {
public:  
    static constexpr int MOD = 1e9+7; 
    typedef long long ll; 
    int n; 

    ll kdnAlgo(vector<int> &nums, int copies) {
        ll currSum = 0; 
        ll maxSum = 0; 

        for(int i = 0; i < copies*n; i++) {
            ll currVal = nums[i%n]; 
            currSum = max(currSum + currVal, currVal); 
            maxSum = max(currSum, maxSum); 
        }

        return maxSum; 
    }

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        n = arr.size(); 

        if(k == 1) 
            return (int)(kdnAlgo(arr, 1) % MOD); 

        int totalSum = accumulate(arr.begin(), arr.end(), 0LL); 
        
        int twoCopyMax = kdnAlgo(arr, 2); 

        if(totalSum <= 0) 
            return (int)(twoCopyMax % MOD); 

        ll maxSum = twoCopyMax + (1LL * (k-2) * totalSum); 

        return (int)(maxSum % MOD); 
    }
};

// TLE: O(N*K) -> O(10^10) for k times traversal overhead 
// SC: O(N) -> traverse in the original arr k times through modulo arithmatic 
class Solution {
public:  
    static constexpr int MOD = 1e9+7; 
    typedef long long ll; 
    int n; 
    ll len;

    int kdnAlgo(vector<int> &nums) {
        ll currSum = nums[0]; 
        ll maxSum = nums[0]; 

        for(int i = 1; i < len; i++) {
            ll currVal = nums[i%n]; 
            currSum = max(currSum + currVal, currVal); 
            maxSum = max(currSum, maxSum); 
        }

        return (int)(max(0LL, maxSum) % MOD); 
    }

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        n = arr.size(); 

        len = 1LL * n * k;  

        int maxSum = kdnAlgo(arr); 

        return maxSum < 0 ? 0 : maxSum; 
    }
};

// MLE: Copying k times overhead takes 10^10 space
class Solution {
public:
    int n, len; 
    int MOD = 1e9+7; 
    typedef long long ll; 

    int kdnAlgo(vector<int> &nums) {
        ll currSum = nums[0]; 
        ll maxSum = nums[0]; 

        for(int i = 1; i < len; i++) {
            currSum = max(currSum + (ll) nums[i], (ll) nums[i]); 
            maxSum = max(currSum, maxSum); 
        }

        return (int)(max(0LL, maxSum) % MOD); 
    }

    int kConcatenationMaxSum(vector<int>& arr, int k) {
        n = arr.size(); 
        vector<int> modArr = arr; 

        k -= 1; 

        while(k--) {
            for(int i = 0; i < n; i++) {
                modArr.push_back(arr[i]); 
            }
        }

        len = modArr.size(); 
        int maxSum = kdnAlgo(modArr); 

        return maxSum < 0 ? 0 : maxSum; 
    }
};