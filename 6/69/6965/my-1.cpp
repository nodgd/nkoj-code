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

const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N, Q;
struct Node {
    int val, sum;
    int fath, son[2];
    int dfn[3];
} node[MAX_N];
int dfn_, s0[MAX_N], seg[1 << 19 | 5];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void dfs(int u, int fa) {
    node[u].fath = fa;
    node[u].dfn[0] = dfn_ + 1;
    if (node[u].son[0]) dfs(node[u].son[0], u);
    node[u].dfn[1] = ++ dfn_;
    if (node[u].son[1]) dfs(node[u].son[1], u);
    node[u].sum = (1ll * node[u].val + node[node[u].son[0]].sum + node[node[u].son[1]].sum) % P;
    node[u].dfn[2] = dfn_;
}

inline void segment_update(int i) {
    seg[i] = 1ll * seg[i << 1] * seg[i << 1 | 1] % P;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        seg[i] = s0[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) {
        seg[i] = mv;
        return;
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(i << 1, l, mid, mp, mv);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, mp, mv);
    }
    segment_update(i);
}
int qres;
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = 1ll * qres * seg[i] % P;
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        node[i].val = read_int();
        node[i].son[0] = read_int();
        node[i].son[1] = read_int();
    }
    dfs(1, 0);
    for (int i = 1; i <= N; i ++) {
        s0[node[i].dfn[1]] = node[i].sum;
    }
    segment_build(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int x = read_int();
        if (op == 2) {
            qres = 1;
            segment_query(1, 1, N, node[x].dfn[0], node[x].dfn[2]);
            printf("%d\n", qres);
        } else {
            int y = node[x].son[op];
            if (!y) continue;
            int fa = node[x].fath;
            if (fa) node[fa].son[x == node[fa].son[1]] = y;
            node[y].fath = fa;
            if (node[x].son[op] = node[y].son[op ^ 1]) {
                node[node[x].son[op]].fath = x;
            }
            node[y].son[op ^ 1] = x;
            node[x].fath = y;
            node[y].sum = node[x].sum;
            node[y].dfn[0] = node[x].dfn[0];
            node[y].dfn[2] = node[x].dfn[2];
            segment_modify(1, 1, N, node[y].dfn[1], node[y].sum);
            node[x].sum = (1ll * node[x].val + node[node[x].son[0]].sum + node[node[x].son[1]].sum) % P;
            segment_modify(1, 1, N, node[x].dfn[1], node[x].sum);
            node[x].dfn[0] = node[x].son[0] ? node[node[x].son[0]].dfn[0] : node[x].dfn[1];
            node[x].dfn[2] = node[x].son[1] ? node[node[x].son[1]].dfn[2] : node[x].dfn[1];
        }
    }
    return 0;
}