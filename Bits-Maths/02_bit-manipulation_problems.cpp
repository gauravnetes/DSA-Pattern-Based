#include <bits/stdc++.h>
using namespace std; 

// swap 2 numbers without using 3rd variable 
void swapTwoNumsWithoutThirdVar(int &a, int &b) {
    a = a ^ b; 
    b = a ^ b; 
    a = a ^ b;
}

// Check if ith bit is set - using Left Shift (<<) 
bool isIthBitSetLS(int n, int i) {
    // return (n & (1 << i)) == (1 << i); 
    return (n & (1 << i)) != 0; // if non-zero number ith bit is set 
}

// Check if ith bit is set - using Right Shift (>>) 
bool isIthBitSetRS(int n, int i) {
    return ((n >> i) & 1) != 0; // if it equals 1 
}

int setIthBit(int num, int i) {
    return num | (1 << i); 
}

int clearIthBit(int num, int i) {
    return num & ~(1 << i); 
}

int toggleIthBit(int num, int i) {
    return num ^ (1 << i); 
}

int removeRightMostSetBit(int num) {
    return num & (num - 1); 
} 

int checkIsPowerOf2(int num) {
    return (num & (num - 1)) == 0; 
}

// TC: O(log2N) -> O(31) -> Worst Case when all bits are set in a 32 bit integer
int countNumberOfSetBits(int num) {
    int cnt = 0; 
    while(num > 0) {
        if((num & 1) == 1) // num % 2 == 1
            cnt++;
        num = num >> 1; // num = num / 2;                             
    }
    return cnt; 
}

// TC: O(Number of Set Bits) -> O(31) at Worst Case
// Better approach as not all bits will be set at every Test Case
int countNumberOfSetBits2(int num) {
    int cnt = 0; 
    while(num != 0) {
        num = num & (num - 1);
        cnt++; 
    }
    return cnt; 
}

int main() {
    int a, b;  
    cin >> a >> b; 

    swapTwoNumsWithoutThirdVar(a, b); 
    cout << a << " " << b << endl;

    bool isSetLS = isIthBitSetLS(13, 1); 
    if(isSetLS) 
        cout << "True" << endl; 
    else 
        cout << "False" << endl; 
        

    bool isSetRS = isIthBitSetRS(13, 2); 
    if(isSetRS) 
        cout << "True" << endl; 
    else 
        cout << "False" << endl; 

    int numAfterIthBitSet = setIthBit(9, 2); // 1001 -> 9  
    cout << numAfterIthBitSet << endl; // 1101 -> 13 (setting 2nd bit) 

    int numAfterIthBitClear = clearIthBit(13, 2); // 1101 -> 13
    cout << numAfterIthBitClear << endl; // 1001 -> 9 

    int  numAfterTogglingIthBit = toggleIthBit(9, 2); // 1001 -> 9 
    cout << numAfterTogglingIthBit << endl; // 1101 -> 13 (toggled the ith bit from 0 to 1)

    int numAfterRemoveRightMostSetBit = removeRightMostSetBit(16); 
    cout << numAfterRemoveRightMostSetBit << endl; 

    bool isPowerOf2 = checkIsPowerOf2(64); // 64 is power of 2
    if(isPowerOf2) 
        cout << "Power of 2" << endl; 
    else 
        cout << "Not Power of 2" << endl; 

    int numberOfSetBits = countNumberOfSetBits(13); // 1101 -> 3 set bits    
    cout << numberOfSetBits << endl; 

    int numberOfSetBits2 = countNumberOfSetBits2(13); // 1101 -> 3 set bits    
    cout << numberOfSetBits2 << endl; 
    return 0; 
}