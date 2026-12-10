#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

class BrowserManager {
private:
    vector<vector<string>> tabHistories;
    vector<int> pagePtr;
    set<int> openIds;
    vector<int> closedHistory;
    int currentTabId;

public:
    BrowserManager() : currentTabId(1) {
        tabHistories.push_back({});
        pagePtr.push_back(-1);

        tabHistories.push_back({"HOME"});
        pagePtr.push_back(0);
        openIds.insert(1);
    }

    void visitPage(const string& site) {
        if (currentTabId == 0) return;
        auto& hist = tabHistories[currentTabId];
        int& pos = pagePtr[currentTabId];
        hist.erase(hist.begin() + pos + 1, hist.end());
        hist.push_back(site);
        ++pos;
    }

    void goBack(int steps) {
        if (currentTabId == 0) return;
        int& pos = pagePtr[currentTabId];
        pos = (pos > steps) ? (pos - steps) : 0;
    }

    void goForward(int steps) {
        if (currentTabId == 0) return;
        int& pos = pagePtr[currentTabId];
        int maxPos = static_cast<int>(tabHistories[currentTabId].size()) - 1;
        pos = (pos + steps < maxPos) ? (pos + steps) : maxPos;
    }

    void openNewTab(const string& site) {
        int assignedId = static_cast<int>(tabHistories.size());
        tabHistories.push_back({site});
        pagePtr.push_back(0);
        openIds.insert(assignedId);
        currentTabId = assignedId;
    }

    void switchTab(int targetId) {
        if (currentTabId == 0) return;
        if (openIds.find(targetId) != openIds.end()) {
            currentTabId = targetId;
        }
    }

    void closeCurrentTab() {
        if (currentTabId == 0) return;
        openIds.erase(currentTabId);
        closedHistory.push_back(currentTabId);
        currentTabId = openIds.empty() ? 0 : *openIds.rbegin();
    }

    void restoreLastClosed() {
        if (closedHistory.empty()) return;
        int revivedId = closedHistory.back();
        closedHistory.pop_back();
        openIds.insert(revivedId);
        currentTabId = revivedId;
    }

    void printSummary() const {
        if (openIds.empty()) {
            cout << "EMPTY";
            return;
        }

        cout << openIds.size() << ' ' << currentTabId << '\n';
        for (auto it = openIds.begin(); it != openIds.end(); ++it) {
            if (it != openIds.begin()) {
                cout << ' ';
            }
            cout << *it;
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int totalOps;
    if (!(cin >> totalOps)) return 0;

    BrowserManager browser;
    string action;

    while (totalOps-- > 0 && (cin >> action)) {
        switch (action[0]) {
            case 'V': {  // VISIT
                string pageName;
                cin >> pageName;
                browser.visitPage(pageName);
                break;
            }
            case 'B': {  // BACK
                int count;
                cin >> count;
                browser.goBack(count);
                break;
            }
            case 'F': {  // FORWARD
                int count;
                cin >> count;
                browser.goForward(count);
                break;
            }
            case 'N': {  // NEW
                string pageName;
                cin >> pageName;
                browser.openNewTab(pageName);
                break;
            }
            case 'S': {  // SWITCH
                int tabId;
                cin >> tabId;
                browser.switchTab(tabId);
                break;
            }
            case 'C': {  // CLOSE
                browser.closeCurrentTab();
                break;
            }
            case 'R': {  // RESTORE
                browser.restoreLastClosed();
                break;
            }
            default:
                break;
        }
    }

    browser.printSummary();
    return 0;
}