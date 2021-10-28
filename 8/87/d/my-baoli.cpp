#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250000 + 5;

int N, M, P;
int fath[MAX_N], son[MAX_N], bro[MAX_N];
int E, e[MAX_N << 1], ep[MAX_N][2];
int el[MAX_N << 1], er[MAX_N << 1];
int bp[MAX_N], bt[MAX_N], cp[MAX_N], ct[MAX_N];
int pl[MAX_N];

void dfs(int u, int fa) {
    for (int v = son[u]; v; v = bro[v]) {
        E ++, e[E] = v << 1;
        ep[v][0] = E;
        dfs(v, u);
        E ++, e[E] = v << 1 | 1;
        ep[v][1] = E;
    }
}
int run(int i, int s) {
    static int vis[MAX_N << 1], vis_, vj[MAX_N << 1], vi[MAX_N << 1];
    vis_ ++;
    for (int j = 0; j < s; j ++, i = er[i]) {
        vi[j] = i;
        if (vis[i] == vis_) {
            return vi[s % (j - vj[i])];
        }
        vis[i] = vis_;
        vj[i] = j;
    }
    return i;
}

int main() {
    scanf("%d%d%d", &N, &M, &P);
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
    }
    for (int i = N; i >= 2; i --) {
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    dfs(1, 0);
    ep[1][1] = E + 1;
    for (int i = 1; i <= E; i ++) {
        el[i] = i - 1;
        er[i] = i + 1;
    }
    el[1] = E;
    er[E] = 1;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == fath[y]) {
            pl[i] = ep[y][0];
        } else {
            pl[i] = ep[x][1];
        }
    }
    for (int day = 1, mc = M; mc && day < N; day ++) {
        mc = 0;
        vector<int> e_rm;
        // printf("day=%d\n", day);
        // printf("pl=");
        // for (int i = 1; i <= M; i ++) {
        //     printf("%d%c", pl[i], i < M ? ' ' : '\n');
        // }
        for (int i = 1; i <= M; i ++) {
            if (bp[i]) continue;
            pl[i] = run(pl[i], P - 1);
            int x = e[pl[i]] >> 1;
            if (!cp[x]) {
                cp[x] = i;
                ct[x] = day;
                e_rm.push_back(x);
            }
        }
        // printf("pl=");
        // for (int i = 1; i <= M; i ++) {
        //     printf("%d%c", pl[i], i < M ? ' ' : '\n');
        // }
        for (int i = 1; i <= M; i ++) {
            if (bp[i]) continue;
            int j = er[pl[i]];
            while (cp[e[j] >> 1]) {
                if (e[j] >> 1 == e[pl[i]] >> 1) break;
                j = ep[e[j] >> 1][0] + ep[e[j] >> 1][1] - j;
                j = er[j];
            }
            if (e[j] >> 1 == e[pl[i]] >> 1) {
                bp[i] = e[pl[i]] >> 1;
                if (e[pl[i]] & 1) bp[i] = fath[bp[i]];
                bt[i] = day;
                // printf("i=%d, bt=%d, bp=%d\n", i, bt[i], bp[i]);
            } else {
                pl[i] = j;
                mc ++;
            }
        }
        for (int x: e_rm) {
            int i = ep[x][0], j = ep[x][1];
            er[el[i]] = er[j];
            er[el[j]] = er[i];
            el[er[i]] = el[j];
            el[er[j]] = el[i];
            el[i] = er[i] = j;
            el[j] = er[j] = i;
        }
        // printf("pl=");
        // for (int i = 1; i <= M; i ++) {
        //     printf("%d%c", pl[i], i < M ? ' ' : '\n');
        // }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d %d\n", bt[i], bp[i]);
    }
    for (int i = 2; i <= N; i ++) {
        printf("%d %d\n", ct[i], cp[i]);
    }
}