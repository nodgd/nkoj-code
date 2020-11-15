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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, h[MAX_N];
int nu, u[MAX_N], nd, d[MAX_N];
unordered_map<int,int> hl;
long long ans;

//f[l] = max - min + rep + l
struct SegmentNode {
    int min, cnt, lazy;
} node[MAX_SEG];

inline void segment_update(int i) {
    SegmentNode &p = node[i], &ls = node[i << 1], &rs = node[i << 1 | 1];
    p.min = min(ls.min, rs.min);
    p.cnt = (p.min == ls.min ? ls.cnt : 0) + (p.min == rs.min ? rs.cnt : 0);
}
inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].min = l;
        node[i].cnt = r - l + 1;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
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
    segment_update(i);
}

int main() {
    N = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= N; i ++) {
        h[i] = read_int();
        for (; nu && h[u[nu]] < h[i]; ) {
            int r = u[nu --];
            segment_modify(1, 1, N, u[nu] + 1, r, -h[r]);
        }
        segment_modify(1, 1, N, u[nu] + 1, i, h[i]);
        u[++ nu] = i;
        for (; nd && h[d[nd]] > h[i]; ) {
            int  r = d[nd --];
            segment_modify(1, 1, N, d[nd] + 1, r, h[r]);
        }
        segment_modify(1, 1, N, d[nd] + 1, i, -h[i]);
        d[++ nd] = i;
        int p = hl.count(h[i]) ? hl[h[i]] : 0;
        hl[h[i]] = i;
        if (p) segment_modify(1, 1, N, 1, p, 1);
        ans += node[1].min == i ? node[1].cnt : 0;
    }
    printf("%lld\n", ans);
    return 0;
}