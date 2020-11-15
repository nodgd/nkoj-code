#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 300000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 1e9;

int N;
int a[MAX_N], ap[MAX_N], c[MAX_N], vis[MAX_N];
long long ans0, ans;
int nu, u[MAX_N], au[MAX_N];
int nd, d[MAX_N], ad[MAX_N];
struct SegmentNode {
    int max, lazy;
} node[MAX_SEG];

inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].max += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].max += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].max += mv;
        node[i].lazy += mv;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
}
int qres;
void segment_query_max(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = max(qres, node[i].max);
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        segment_query_max(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query_max(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ap[a[i]] = i;
        for (int j = a[i]; j <= N; j += j & -j) {
            ans0 += c[j];
        }
        for (int j = a[i]; j >= 1; j -= j & -j) {
            c[j] ++;
        }
    }
    // printf("ans0=%lld\n", ans0);
    ans = ans0;
    for (int i = 1; i <= N; i ++) {
        if (nu == 0 || a[u[nu]] < a[i]) {
            u[++ nu] = i;
            vis[i] |= 1;
        }
    }
    for (int i = N; i >= 1; i --) {
        if (nd == 0 || a[i] < a[d[nd]]) {
            d[++ nd] = i;
            vis[i] |= 2;
        }
    }
    for (int i = 1; i < nd - i + 1; i ++) {
        swap(d[i], d[nd - i + 1]);
    }
    for (int i = 1; i <= nu; i ++) {
        au[i] = a[u[i]];
        // printf("[%d]%d, ", u[i], au[i]);
    }
    // printf("\n");
    for (int i = 1; i <= nd; i ++) {
        ad[i] = a[d[i]];
        // printf("[%d]%d, ", d[i], ad[i]);
    }
    // printf("\n");
    int i1 = 1, v2 = 1;
    auto get_u_lr = [&] (int i, int &l, int &r) {
        l = lower_bound(au + 1, au + 1 + nu, a[i]) - au;
        r = lower_bound(u + 1, u + 1 + nu, i) - u - 1;
    };
    for (int ii = 1; ii <= nd; ii ++) {
        int i = d[ii], l = 0, r = 0;
        for (; i1 <= N && i1 <= i; i1 ++) {
            if (!vis[i1]) {
                get_u_lr(i1, l, r);
                // printf("    i1=%d, l=%d, r=%d\n", i1, l, r);
                segment_modify(1, 1, nu, l, r, 1);
            }
        }
        for (; v2 <= N && v2 <= a[i]; v2 ++) {
            int i2 = ap[v2];
            if (!vis[i2]) {
                get_u_lr(i2, l, r);
                // printf("    i2=%d, l=%d, r=%d\n", i2, l, r);
                segment_modify(1, 1, nu, l, r, -1);
            }
        }
        get_u_lr(i, l, r);
        qres = 0;
        segment_query_max(1, 1, nu, l, r);
        // printf("i=%d, l=%d, r=%d, qres=%d\n", i, l, r, qres);
        ans = min(ans, ans0 - qres * 2);
    }
    printf("%lld\n", ans);
    return 0;
}