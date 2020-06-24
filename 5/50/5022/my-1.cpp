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
const int K = 30;

int N, M, Q;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int xsum[MAX_N], a[MAX_N];
struct SegmentNode {
    int n, b[31];
    inline int query(register int x) {
        for (register int i = 0; i < n && x; i ++) {
            x = min(x, x ^ b[i]);
        }
        return x;
    }
    inline void push(register int x) {
        for (register int i = 0; i < n && x; i ++) {
            x = min(x, x ^ b[i]);
        }
        if (x) {
            b[n ++] = x;
        }
    }
    inline void push(const SegmentNode &p) {
        for (int i = 0; i < p.n && n < K; i ++) {
            push(p.b[i]);
        }
    }
} node[MAX_SEG], res;

void dfs_xsum(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            xsum[v] = xsum[u] ^ ez[j];
            dfs_xsum(v, u);
        }
    }
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].push(a[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1];
        node[i].push(node[i << 1 | 1]);
    }
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        res.push(node[i]);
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
    M = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_xsum(1, 0);
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        a[i] = z ^ xsum[x] ^ xsum[y];
    }
    segment_build(1, 1, M);
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        int y = read_int();
        int l = read_int();
        int r = read_int();
        res.n = 0;
        segment_query(1, 1, M, l, r);
        int z = res.query(xsum[x] ^ xsum[y]);
        printf("%d\n", z);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}