#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

const int INF = 1e9;

vector<vector<pair<int, int>>> g;
vector<int> cost, disc, low, bcc, bccMin, st;
int clk = 0, bccCnt = 0;

void dfs(int u, int parentEdge) {
    disc[u] = low[u] = ++clk;
    st.push_back(u);

    for (auto &edge : g[u]) {
        int v = edge.first;
        int eid = edge.second;
        if (eid == parentEdge) continue;

        if (!disc[v]) {
            dfs(v, eid);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], disc[v]);
        }
    }

    if (low[u] == disc[u]) {
        int cheapest = INF;
        while (true) {
            int node = st.back();
            st.pop_back();
            bcc[node] = bccCnt;
            if (cost[node] < cheapest) cheapest = cost[node];
            if (node == u) break;
        }
        bccMin.push_back(cheapest);
        bccCnt++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    cost.resize(n + 1);
    for (int i = 1; i <= n; i++) 
        cin >> cost[i];

    g.assign(n + 1, {});
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }

    disc.assign(n + 1, 0);
    low.assign(n + 1, 0);
    bcc.assign(n + 1, -1);

    for (int i = 1; i <= n; i++) {
        if (!disc[i]) dfs(i, -1);
    }

    if (bccCnt == 1) {
        cout << 0;
        return 0;
    }

    vector<int> deg(bccCnt, 0);
    for (auto &e : edges) {
        int a = bcc[e.first]; 
        int b = bcc[e.second];
        if (a != b) {
            deg[a]++;
            deg[b]++;
        }
    }

    long long ans = 0;
    int extra = 0, minAll = INF;

    for (int i = 0; i < bccCnt; i++) {
        minAll = min(minAll, bccMin[i]);
        if (deg[i] < 2) {
            int need = 2 - deg[i];
            extra += need;
            ans += 1LL * need * bccMin[i];
        }
    }

    if (extra & 1) 
        ans += minAll;

    cout << ans;
    return 0;
}