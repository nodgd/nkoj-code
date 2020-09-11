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

typedef long long i64;

const int MAX_N = 1000000 + 5;
const int MAX_SEG = 1 << 21 | 5;

int N, M;
i64 ans;
int a[MAX_N], anext[MAX_N], alast[MAX_N], b[MAX_N];
struct SegmentNode {
    i64 max, lazy;
} node[MAX_SEG];

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].max += mv;
        node[i].lazy += mv;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    node[i].max = node[i].lazy + max(node[i << 1].max, node[i << 1 | 1].max);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = 1; i <= M; i ++) {
        if (alast[i] <= N) {
            segment_modify(1, 1, N, alast[i], anext[alast[i]] - 1, b[i]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        ans = max(ans, node[1].max);
        segment_modify(1, 1, N, i, anext[i] - 1, -b[a[i]]);
        if (anext[i] <= N) {
            segment_modify(1, 1, N, anext[i], anext[anext[i]] - 1, b[a[i]]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}