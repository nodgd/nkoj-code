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

typedef unsigned char u8;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int TAK = *(const int*)"TAK\n";
const int NIE = *(const int*)"NIE\n";

int N, M;
int a[MAX_N], b[MAX_N], leaf[MAX_N];
u8 f[MAX_SEG], ft[1 << 8];
int ans[1 << 20];

#define msg_one(i) (            \
    (a[i] <= a[i + 1]) |        \
    (a[i] <= b[i + 1]) << 1 |   \
    (b[i] <= a[i + 1]) << 2 |   \
    (b[i] <= b[i + 1]) << 3     \
)

void segment_build(int i, int l, int r) {
    if (l == r) {
        f[i] = msg_one(l);
        leaf[l] = i;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        f[i] = ft[f[i << 1] | f[i << 1 | 1] << 4];
    }
}
void segment_modify(int p) {
    register int i = leaf[p];
    f[i] = msg_one(p);
    for (i >>= 1; i; i >>= 1) {
        f[i] = ft[f[i << 1] | f[i << 1 | 1] << 4];
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        a[i] = x < y ? x : y;
        b[i] = x < y ? y : x;
    }
    for (int f0 = 0; f0 < 16; f0 ++) {
        for (int f1 = 0; f1 < 16; f1 ++) {
            ft[f0 | f1 << 4] = 
            (f0 & f1 | f0 >> 1 & f1 >> 2) & 1 |
            (f0 << 1 & f1 | f0 & f1 >> 2) & 2 |
            (f0 & f1 << 2 | f0 >> 1 & f1) & 4 |
            (f0 << 1 & f1 << 2 | f0 & f1) & 8;
        }
    }
    segment_build(1, 1, N - 1);
    M = read_int();
    for (int i = 0; i < M; i ++) {
        int x = read_int();
        int y = read_int();
        swap(a[x], a[y]);
        swap(b[x], b[y]);
        if (x > 1) segment_modify(x - 1);
        if (x < N) segment_modify(x);
        if (y > 1) segment_modify(y - 1);
        if (y < N) segment_modify(y);
        ans[i] = f[1] & 2 ? TAK : NIE;
    }
    fwrite(ans, 4, M, stdout);
    return 0;
}