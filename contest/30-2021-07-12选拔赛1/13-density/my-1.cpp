#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, Q, am[MAX_N], av[MAX_N], ap[MAX_N];
int trs[MAX_N], trb[MAX_N], dfn[MAX_N][2], dfn_;
int qk[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N];
int seg[MAX_SEG];

void dfs_init(int u) {
    dfn[u][0] = ++ dfn_;
    for (int v = trs[u]; v; v = trb[v]) dfs_init(v);
    dfn[u][1] = dfn_;
}
bool cmp_by_mass(int i, int j) {
    return am[i] > am[j];
}
void update_rho(int &i, int j) {
    long long t;
    if (!i || j && ((t = 1ll * am[i] * av[j] - 1ll * am[j] * av[i]) < 0 || t == 0 && i < j)) i = j;
}
void segment_query(int i, int l, int r, int ql, int qr, int &qa) {
    if (ql <= l && r <= qr) return update_rho(qa, seg[i]);
    if (ql <= l + r >> 1) segment_query(i << 1, l, l + r >> 1, ql, qr, qa);
    if (l + r >> 1 < qr) segment_query(i << 1 | 1, l + r + 2 >> 1, r, ql, qr, qa);
}
void segment_insert(int i, int l, int r, int mp, int mv) {
    update_rho(seg[i], mv);
    if (l == r) return;
    if (mp <= l + r >> 1) segment_insert(i << 1, l, l + r >> 1, mp, mv);
    else segment_insert(i << 1 | 1, l + r + 2 >> 1, r, mp, mv);
}
int main() {
    scanf("%d%d%d%d", &N, &Q, &am[1], &av[1]);
    for (int i = 2, fa; i <= N; i ++) {
        scanf("%d%d%d", &fa, &am[i], &av[i]);
        trb[i] = trs[++ fa], trs[fa] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        scanf("%d", &qk[i]);
        qk[i] ++, qnext[i] = qlast[qk[i]], qlast[qk[i]] = i;
    }
    dfs_init(1);
    for (int i = 1; i <= N; i ++) ap[i] = i;
    sort(ap + 1, ap + 1 + N, cmp_by_mass);
    for (int i = 1, u; i <= N; i ++) {
        for (int j = qlast[u = ap[i]]; j; j = qnext[j]) {
            segment_query(1, 1, N, dfn[qk[j]][0], dfn[qk[j]][1], qans[j]);
        }
        segment_insert(1, 1, N, dfn[u][0], u);
    }
    for (int i = 1; i <= Q; i ++) printf("%d\n", qans[i] - 1);
    return 0;
}