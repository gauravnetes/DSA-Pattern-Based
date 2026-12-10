#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n, q, p[25], reopen_idx[25];
ll rlim, cdlen, cap[25], rcap[25], rsk[25], uni[25], runi[25];
bool blk[25], cd[25];

int rc = 0, src[60], dst[60], esc[60], st[60], fails[60], dist_r[60];
ll dem[60], need[60], prio[60], dl[60], cr_time[60];
vector<int> path_r[60];

bool open_zone(int x) {
    for (; x; x = p[x]) if (blk[x]) return false;
    return true;
}

int depth(int x) {
    int d = 0;
    for (; x != 1; x = p[x]) d++;
    return d;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    if (!(cin >> n >> q >> rlim >> cdlen)) return 0;
    for (int i = 2; i <= n; i++) cin >> p[i];
    for (int i = 1; i <= n; i++) cin >> cap[i];
    for (int i = 1; i <= n; i++) cin >> rsk[i];
    for (int i = 1; i <= n; i++) cin >> uni[i];
    fill(reopen_idx, reopen_idx + 25, -1);

    vector<array<ll, 4>> ev;
    vector<bool> done;
    ll t = 0, ans = 0;

    while (q--) {
        char c;
        cin >> c;

        if (c == 'A') {
            int id = ++rc;
            cin >> src[id] >> dst[id] >> dem[id] >> need[id] >> prio[id] >> dl[id];
            cr_time[id] = t;
            if (dl[id] < t) {
                st[id] = 0;
            } else {
                st[id] = 1;
                ev.push_back({dl[id] + 1, 5, id, 0});
                done.push_back(false);
            }
        } else if (c == 'D') {
            int b = -1;
            for (int i = 1; i <= rc; i++) {
                if (st[i] != 1) continue;
                if (b == -1) { b = i; continue; }
                if (prio[i] != prio[b]) { if (prio[i] > prio[b]) b = i; }
                else if (dl[i] != dl[b]) { if (dl[i] < dl[b]) b = i; }
                else if (cr_time[i] != cr_time[b]) { if (cr_time[i] < cr_time[b]) b = i; }
            }
            if (b == -1) continue;

            bool vis[25] = {};
            for (int x = src[b]; x; x = p[x]) vis[x] = true;
            int lca = dst[b];
            while (!vis[lca]) lca = p[lca];

            vector<int> rt, tmp;
            for (int x = src[b]; x != lca; x = p[x]) rt.push_back(x);
            rt.push_back(lca);
            for (int x = dst[b]; x != lca; x = p[x]) tmp.push_back(x);
            while (!tmp.empty()) { rt.push_back(tmp.back()); tmp.pop_back(); }

            ll rsum = 0;
            bool ok = true;
            for (int z : rt) {
                if (!open_zone(z)) { ok = false; break; }
                rsum += rsk[z];
                if (dem[b] > 0 && cap[z] - rcap[z] < dem[b]) { ok = false; break; }
            }
            if (rsum > rlim) ok = false;

            int e = -1;
            if (ok) {
                for (int x = src[b]; x; x = p[x]) {
                    if (!cd[x] && open_zone(x) && uni[x] - runi[x] >= need[b]) {
                        e = x;
                        break;
                    }
                }
            }

            if (ok && e != -1) {
                st[b] = 2;
                esc[b] = e;
                path_r[b] = rt;
                dist_r[b] = (int)rt.size() - 1;
                if (dem[b] > 0) for (int z : rt) rcap[z] += dem[b];
                if (need[b] > 0) runi[e] += need[b];
                cd[e] = true;
                ev.push_back({t + cdlen, 4, e, 0});
                done.push_back(false);
                ev.push_back({t + dist_r[b] + 1, 2, b, 0});
                done.push_back(false);
            } else {
                fails[b]++;
                if (fails[b] == 3) st[b] = 4;
                else if (prio[b] > 0) prio[b]--;
            }
        } else if (c == 'T') {
            ll x;
            cin >> x;
            t += x;
            while (true) {
                int best = -1;
                for (int i = 0; i < (int)ev.size(); i++) {
                    if (done[i] || ev[i][0] > t) continue;
                    if (best == -1) { best = i; continue; }
                    if (ev[i][0] != ev[best][0]) { if (ev[i][0] < ev[best][0]) best = i; }
                    else if (ev[i][1] != ev[best][1]) { if (ev[i][1] < ev[best][1]) best = i; }
                    else if (ev[i][2] != ev[best][2]) { if (ev[i][2] < ev[best][2]) best = i; }
                }
                if (best == -1) break;
                done[best] = true;
                int tp = ev[best][1], k = ev[best][2];
                ll val = ev[best][3];

                if (tp == 1) {
                    for (int z = 1; z <= n; z++) {
                        for (int cur = z; cur; cur = p[cur]) {
                            if (cur == k) { rsk[z] += val; break; }
                        }
                    }
                } else if (tp == 2) {
                    if (st[k] == 2) {
                        st[k] = 3;
                        if (dem[k] > 0) for (int z : path_r[k]) rcap[z] -= dem[k];
                        if (need[k] > 0) runi[esc[k]] -= need[k];
                        ans += dem[k] * (dist_r[k] + 1) + need[k] * (depth(src[k]) - depth(esc[k]));
                    }
                } else if (tp == 3) {
                    blk[k] = false;
                    reopen_idx[k] = -1;
                } else if (tp == 4) {
                    cd[k] = false;
                } else if (tp == 5) {
                    if (st[k] == 1) st[k] = 6;
                }
            }
        } else if (c == 'B') {
            int z; ll dur;
            cin >> z >> dur;
            if (!blk[z]) {
                blk[z] = true;
                reopen_idx[z] = (int)ev.size();
                ev.push_back({t + dur, 3, z, 0});
                done.push_back(false);
            }
        } else if (c == 'R') {
            int z;
            cin >> z;
            if (blk[z]) {
                blk[z] = false;
                if (reopen_idx[z] != -1) {
                    done[reopen_idx[z]] = true;
                    reopen_idx[z] = -1;
                }
            }
        } else if (c == 'W') {
            int z; ll dlt, del;
            cin >> z >> dlt >> del;
            ev.push_back({t + del, 1, z, dlt});
            done.push_back(false);
        } else if (c == 'S') {
            int z; ll ci, ui;
            cin >> z >> ci >> ui;
            cap[z] += ci;
            uni[z] += ui;
        } else if (c == 'C') {
            int id;
            cin >> id;
            if (id >= 1 && id <= rc) {
                if (st[id] == 1) st[id] = 5;
                else if (st[id] == 2) {
                    st[id] = 5;
                    if (dem[id] > 0) for (int z : path_r[id]) rcap[z] -= dem[id];
                    if (need[id] > 0) runi[esc[id]] -= need[id];
                }
            }
        }
    }

    cout << ans;
    return 0;
}