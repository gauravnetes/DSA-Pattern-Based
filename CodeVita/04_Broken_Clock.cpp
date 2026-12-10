#include <array> 
#include <iostream> 
#include <string> 

using namespace std; 

enum clockMode {
    NORMAL = 0, 
    ALTERNATE = 1, 
    RECOVERY = 2
}; 

const array<string, 10> SEVEN_SEGMENT_LAYOUT = {
    "abcdef", "bc", "abdeg", "abcdg", "bcfg", 
    "acdfg", "acdefg", "abc", "abcdefg", "abcdfg"
}; 

const array<array<int, 10>, 3> TRANSITION_TABLE = {{
    {0, 1, 2, 9, 4, 5, 6, 7, 3, 0}, // NORMAL 
    {8, 7, 3, 5, 6, 9, 4, 1, 0, 2}, // ALTERNATE 
    {6, 1, 5, 3, 0, 8, 2, 9, 4, 7}  // RECOVERY 
}}; 

const int POS_FIX[4][2] = {
    {2, 3}, 
    {7, 1}, 
    {4, 6}, 
    {9, 0}
}; 

pair<int, int> traceSubstitutionChain(int mode, int startDigit, const bool isDigitBroken[10]) {
    if(!isDigitBroken[startDigit]) {
        return {startDigit, 0}; 
    }

    bool vis[10] = {false}; 
    int currDigit = startDigit; 
    vis[currDigit] = true; 
    int stepCnt = 0; 

    while(true) {
        currDigit = TRANSITION_TABLE[mode][currDigit]; 
        stepCnt++; 
        if(!isDigitBroken[currDigit] || vis[currDigit]) {
            return {currDigit, stepCnt}; 
        }

        vis[currDigit] = true; 
    }
}

int main() {
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 

    string initialTimeText; 
    int minsToRun; 
    if(!(cin >> initialTimeText >> minsToRun))
        return 0; 

    int hours = stoi(initialTimeText.substr(0, 2)); 
    int mins = stoi(initialTimeText.substr(3, 2)); 

    bool isSegmentBroken[7] = {false}; 
    string token;
    while(cin >> token) {
        if(token.size() == 1 && token[0] >= 'a' && token[0] <= 'g') 
            isSegmentBroken[token[0] - 'a'] = true;  
    }

    bool isDigitBroken[10] = {false}; 
    for(int d = 0; d < 10; d++) {
        for(char seg : SEVEN_SEGMENT_LAYOUT[d]) {
            if(isSegmentBroken[seg - 'a']) {
                isDigitBroken[d] = true; 
                break; 
            }
        }
    }

    pair<int, int> transitionCache[3][10]; 
    for(int mode = 0; mode < 3; mode++) {
        for(int d = 0; d < 10; d++) {
            transitionCache[mode][d] = traceSubstitutionChain(mode, d, isDigitBroken); 
        }
    }

    int baseMode = NORMAL; 
    bool recoveryNextMinute = false; 
    string prevFrame = ""; 
    string currFrame = "0000"; 
    long long totalChanges = 0; 

    for(int elapsed = 1; elapsed <= minsToRun; elapsed++) {
        mins++; 
        if(mins == 60) {
            mins = 0; 
            hours = (hours + 1) % 24; 
        }

        if(elapsed % 10 == 0) {
            baseMode = (baseMode == NORMAL) ? ALTERNATE : NORMAL; 
        }

        bool inRecovery = (elapsed % 30 == 0) || recoveryNextMinute; 
        recoveryNextMinute = false; 

        int clockDigits[4] = {hours / 10, hours % 10, mins / 10, mins % 10}; 
        int activeMode = inRecovery ? RECOVERY : baseMode; 

        for(int slot = 0; slot < 4; slot++) {
            auto outcome = transitionCache[activeMode][clockDigits[slot]]; 
            int resolvedDigit = outcome.first; 
            int changeUsed = outcome.second; 

            totalChanges += changeUsed; 

            if(resolvedDigit == POS_FIX[slot][0]) {
                resolvedDigit = POS_FIX[slot][1]; 
            }

            currFrame[slot] = static_cast<char>('0' + resolvedDigit); 
            if(!inRecovery) {
                if(changeUsed > 0) {
                    activeMode = (baseMode == NORMAL) ? ALTERNATE : NORMAL; 
                } else {
                    activeMode = baseMode; 
                }
            }
        }

        if(elapsed > 1 && currFrame == prevFrame) 
            recoveryNextMinute = true; 
        prevFrame = currFrame; 
    }

    cout << totalChanges << '\n'; 
    cout << currFrame[0] << currFrame[1] << ':' << currFrame[2] << currFrame[3]; 

    return 0; 
}