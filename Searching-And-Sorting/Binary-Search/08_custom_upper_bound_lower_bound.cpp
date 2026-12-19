#include<bits/stdc++.h>
using namespace std; 


int upperBound(const vector<int>& nums, int target) {
    int l = 0, r = nums.size(); // [0, n)

    while (l < r) {
        int mid = l + (r - l) / 2;
        if (nums[mid] > target) {
            r = mid;     // mid could be the first > target
        } else {
            l = mid + 1; // mid is <= target
        }
    }
    return l; // l == r
}

int lowerBound(const vector<int>& nums, int target) {
    int l = 0, r = nums.size(); // [0, n)

    while (l < r) {
        int mid = l + (r - l) / 2;
        if (nums[mid] >= target) {
            r = mid;     // mid could be the first >= target
        } else {
            l = mid + 1; // mid is too small
        }
    }
    return l; // l == r
}