#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250 + 5;
const int MAX_V = 125000 + 5;
const int MAX_E = 1e6 + 5;

int N, M, Q;
int fath[MAX_N], lid[MAX_N], rid[MAX_N], id_;
vector<int> son[MAX_N];
int qr[MAX_N], qa[MAX_N], qb[MAX_N], qx[MAX_N];

int V, ver[MAX_N][MAX_N];
int E, elast[MAX_E], ey[MAX_E << 1], enext[MAX_E << 1];


void dfs_init(int u) {
    lid[u] = ++ id_;
    for (int v: son[u]) {
        dfs_init(v);
    }
    rid[u] = id_;
}
void add_edge(int x, int y, int ty = 0) {
    E ++, ey[E] = y, enext[E] = elast[x], elast[x] = E;
    if (!ty) return;
    x ^= 1, y ^= 1;
    E ++, ey[E] = x, enext[E] = elast[y], elast[y] = E;
}


int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &fath[i]);
        son[fath[i]].push_back(i);
    }
    dfs_init(0);
    scanf("%d%d", &M, &Q);
    V = 2, E = 2;
    for (int i = 1; i <= M; i ++) {
        for (int x = 1; x <= N; x ++) {
            ver[i][x] = V, V += 2;
        }
    }
    for (int i = 1; i <= M; i ++) {
        for (int x = 0; x <= N; x ++) {
            if (x && fath[x]) {
                add_edge(ver[i][x], ver[i][fath[x]], 1);
            }
            int sz = son[x].size(), la = 0;
            for (int j = 0; j < sz; j ++) {
                int y = son[x][j];
                if (!la) {
                    la = ver[i][y] ^ 1;
                } else {
                    add_edge(ver[i][y], la);
                    if (j + 1 < sz) {
                        add_edge(V + 1, la);
                        add_edge(V + 1, ver[i][y] ^ 1);
                        la = ++ V;
                    }
                }
            }
            la = 0;
            for (int j = sz - 1; j >= 0; j --) {
                int y = son[x][j];
                if (!la) {
                    la = ver[i][y] ^ 1;
                } else {
                    add_edge(ver[i][y], la);
                    if (j > 0) {
                        add_edge(V + 1, la);
                        add_edge(V + 1, ver[i][y] ^ 1);
                        la = ++ V;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        scanf("%d", &qr[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        scanf("%d", &qa[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        scanf("%d", &qb[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        scanf("%d", &qx[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int r = 0;
        if (lid[qr[i]] < lid[qx[i]] && lid[qx[i]] <= rid[qr[i]]) {
            r = fath[qx[i]];
        } else if (qr[i] != qx[i]) {
            r = *lower_bound(son[qx[i]].begin(), son[qx[i]].end(), qr[i], [] (int i, int j) { return rid[i] <= rid[j]; });
        }
        for 



    }

}