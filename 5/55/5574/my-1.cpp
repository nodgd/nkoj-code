#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

const int MAX_N = 200000 + 5;

int N, M;
int a[MAX_N], tr_son[MAX_N], tr_bro[MAX_N];
int dfi[MAX_N][2], dfi_;
int aid[MAX_N], f[MAX_N];

struct SegmentNode {
    int max, lazy;
};
SegmentNode node[1 << 19 | 5];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j] || a[i] == a[j] && i < j;
}

void dfs(int u, int fa) {
    dfi[u][0] = dfi_ + 1;
    dfi_ += !tr_son[u];
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        dfs(v, u);
    }
    dfi[u][1] = dfi_;
}

int segment_addquery(int i, int l, int r, int al, int ar) {
    if (al <= l && r <= ar) {
        node[i].max ++;
        node[i].lazy ++;
        return node[i].max;
    }
    int res = 0, mid = l + r >> 1;
    if (al <= mid) {
        res = max(res, segment_addquery(i << 1, l, mid, al, ar));
    }
    if (mid + 1 <= ar) {
        res = max(res, segment_addquery(i << 1 | 1, mid + 1, r, al, ar));
    }
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max) + node[i].lazy;
    return res + node[i].lazy;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        aid[i] = i;
    }
    sort(aid + 1, aid + 1 + N, cmp_by_a);
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        tr_bro[i] = tr_son[fa];
        tr_son[fa] = i;
    }
    dfs(1, 0);
    for (int i = N; i >= 1; i --) {
        int u = aid[i];
        int k = segment_addquery(1, 1, N, dfi[u][0], dfi[u][1]);
        M = M < k ? k : M;
        f[k] = f[k] < a[u] ? a[u] : f[k];
    }
    i64 ans = 0;
    for (int i = 1; i <= M; i ++) {
        ans += f[i];
    }
    printf("%lld\n", ans);
    return 0;    
}