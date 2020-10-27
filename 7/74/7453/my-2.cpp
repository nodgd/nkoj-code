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

int N, Q;
int rk[MAX_N][3], mrk[MAX_N], seg0[MAX_N];
struct SegmentNode {
    int max, pos, lazy;
} node[MAX_SEG];

inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].max += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].max += lz;
    node[i << 1 | 1].lazy += lz;
}
inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
    node[i].pos = node[i].max == node[i << 1].max ? node[i << 1].pos : node[i << 1 | 1].pos;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].max = seg0[l];
        node[i].pos = l;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_add(int i, int l, int r, int ml, int mr, int mv) {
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
        segment_add(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    Q = read_int();
    for (int k = 0; k < 3; k ++) {
        for (int i = 1; i <= N; i ++) {
            rk[read_int()][k] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        mrk[i] = max(rk[i][0], max(rk[i][1], rk[i][2]));
        seg0[mrk[i]] += 1;
    }
    for (int i = 1; i <= N; i ++) {
        seg0[i] += seg0[i - 1] - 1;
    }
    segment_build(1, 1, N);
    for (int k = 1; k <= Q; k ++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int();
            printf(mrk[x] <= node[1].pos ? "DA\n" : "NE\n");
        } else {
            int p = read_int() - 1;
            int x = read_int();
            int y = read_int();
            segment_add(1, 1, N, mrk[x], N, -1);
            segment_add(1, 1, N, mrk[y], N, -1);
            swap(rk[x][p], rk[y][p]);
            mrk[x] = max(rk[x][0], max(rk[x][1], rk[x][2]));
            mrk[y] = max(rk[y][0], max(rk[y][1], rk[y][2]));
            segment_add(1, 1, N, mrk[x], N, 1);
            segment_add(1, 1, N, mrk[y], N, 1);
        }
    }
    return 0;
}