#include <bits/stdc++.h>
using namespace std;

int R, C, grid[30][30];
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};

string rname[15], mv[15];
int rr[15], rc[15], rd[15], strn[15];
bool alive[15], has_cp[15];
int cpr[15], cpc[15], cpd[15], cps[15];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    if (!(cin >> R >> C)) return 0;

    map<string, pair<int, int>> spos;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            string s;
            cin >> s;
            if (s == "#") grid[i][j] = 1;
            else if (s == ".") grid[i][j] = 0;
            else if (s[0] == 'c') grid[i][j] = 2;
            else spos[s] = {i, j};
        }
    }

    int k = (int)spos.size();
    map<string, int> idx;
    for (int i = 0; i < k; i++) {
        cin >> rname[i];
        idx[rname[i]] = i;
        rr[i] = spos[rname[i]].first;
        rc[i] = spos[rname[i]].second;
        alive[i] = true;
    }

    for (int i = 0; i < k; i++) cin >> mv[i];

    for (int i = 0; i < k; i++) {
        string nm, d;
        cin >> nm >> d;
        int id = idx[nm];
        if (d == "north") rd[id] = 0;
        else if (d == "east") rd[id] = 1;
        else if (d == "south") rd[id] = 2;
        else rd[id] = 3;
    }

    int len = k ? (int)mv[0].size() : 0;

    for (int step = 0; step < len; step++) {
        for (int i = 0; i < k; i++) {
            if (!alive[i]) continue;
            char ch = mv[i][step];
            if (ch == 'L') rd[i] = (rd[i] + 3) % 4;
            else if (ch == 'R') rd[i] = (rd[i] + 1) % 4;

            int nr = rr[i] + dr[rd[i]];
            int nc = rc[i] + dc[rd[i]];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] != 1) {
                rr[i] = nr;
                rc[i] = nc;
            }
        }

        vector<pair<int, int>> used_cp;
        for (int i = 0; i < k; i++) {
            if (!alive[i]) continue;
            if (grid[rr[i]][rc[i]] == 2) {
                strn[i] += 10;
                has_cp[i] = true;
                cpr[i] = rr[i];
                cpc[i] = rc[i];
                cpd[i] = rd[i];
                cps[i] = strn[i];
                used_cp.push_back({rr[i], rc[i]});
            }
        }
        for (auto &p : used_cp) grid[p.first][p.second] = 3;

        bool dead_cell[15] = {}, dead_las[15] = {}, got_kill[15] = {};

        for (int i = 0; i < k; i++) {
            if (!alive[i]) continue;
            for (int j = i + 1; j < k; j++) {
                if (!alive[j]) continue;
                if (rr[i] == rr[j] && rc[i] == rc[j] && rname[i][0] != rname[j][0]) {
                    if (strn[i] > strn[j]) { dead_cell[j] = true; got_kill[i] = true; }
                    else if (strn[i] < strn[j]) { dead_cell[i] = true; got_kill[j] = true; }
                    else { dead_cell[i] = true; dead_cell[j] = true; }
                }
            }
        }

        bool hit[15][15] = {};
        for (int i = 0; i < k; i++) {
            if (!alive[i] || dead_cell[i]) continue;
            int nr = rr[i] + dr[rd[i]];
            int nc = rc[i] + dc[rd[i]];
            while (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] != 1) {
                bool stop = false;
                for (int j = 0; j < k; j++) {
                    if (j == i || !alive[j] || dead_cell[j]) continue;
                    if (rr[j] == nr && rc[j] == nc) {
                        stop = true;
                        if (rname[i][0] != rname[j][0]) hit[i][j] = true;
                    }
                }
                if (stop) break;
                nr += dr[rd[i]];
                nc += dc[rd[i]];
            }
        }

        for (int i = 0; i < k; i++) {
            for (int j = 0; j < k; j++) {
                if (!hit[i][j]) continue;
                if (hit[j][i]) {
                    if (strn[i] > strn[j]) { dead_las[j] = true; got_kill[i] = true; }
                    else if (strn[i] < strn[j]) { dead_las[i] = true; got_kill[j] = true; }
                    else { dead_las[i] = true; dead_las[j] = true; }
                } else {
                    dead_las[j] = true;
                    got_kill[i] = true;
                }
            }
        }

        for (int i = 0; i < k; i++) {
            if (!alive[i]) continue;
            if (dead_cell[i] || dead_las[i]) {
                if (has_cp[i]) {
                    rr[i] = cpr[i];
                    rc[i] = cpc[i];
                    rd[i] = cpd[i];
                    strn[i] = cps[i];
                } else {
                    alive[i] = false;
                }
            } else if (got_kill[i]) {
                strn[i] += 5;
            }
        }
    }

    vector<pair<string, int>> surv;
    for (int i = 0; i < k; i++) {
        if (alive[i]) surv.push_back({rname[i], strn[i]});
    }

    if (surv.empty()) {
        cout << 0;
    } else {
        sort(surv.begin(), surv.end());
        for (int i = 0; i < (int)surv.size(); i++) {
            if (i) cout << '\n';
            cout << surv[i].first << ' ' << surv[i].second;
        }
    }
    return 0;
}