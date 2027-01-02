#include <bits/stdc++.h>
using namespace std; 

// binary -> decimal (STL) 
int binaryToDecimalSTL(string s) {
    int deci = stoi(s, nullptr, 2); // 115 (up to 31 bits)
    // long long deci64 = stoll(s, nullptr, 2); // up to 63 bits 

    return deci; 
}

// decimal -> binary (STL)
string decimalToBinarySTL(int num) {
    string bin = bitset<32>(num).to_string(); // num = 115 -> "00000000000000000000000001110011"
    bin.erase(0, min(bin.find_first_not_of('0'), bin.size() - 1)); // cuts off the initial 0s -> 1110011

    return bin; 
}

// binary -> decimal
int binaryToDecimal(string s) {
    int n = s.length(), powerOf2 = 1, num = 0; 

    for(int i = n-1; i >= 0; i--) {
        if(s[i] == '1') 
            num += powerOf2; 

        powerOf2 *= 2; 
    }

    return num; 
}

// decimal -> binary 
string decimalToBinary(int num) {
    if(num == 0) 
        return "0"; 

    string res = ""; 

    while(num > 0) {
        if(num % 2 == 1) 
            res += '1'; 
        else 
            res += '0'; 

        num /= 2; 
    }

    reverse(res.begin(), res.end()); 
    return res; 
}

int main() {
    string s; 
    cin >> s; 

    int num; 
    cin >> num; 

    cout << binaryToDecimalSTL(s) << endl; 
    cout << decimalToBinarySTL(num) << endl; 

    return 0; 
}