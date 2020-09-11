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
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 1e9;
const int TAK = *(const int*)"TAK\n";
const int NIE = *(const int*)"NIE\n";

int N, M;
int a[MAX_N][2], leaf[MAX_N];
int f[MAX_SEG][2];
int ans[1 << 20];

inline void segment_update(int i, int l, int r) {
    register int *am = a[l + r + 2 >> 1];
    register int *fi = f[i];
    register int *fl = f[i << 1];
    register int *fr = f[i << 1 | 1];
    fi[0] = fl[0] <= am[0] ? fr[0] : fl[0] <= am[1] ? fr[1] : INF32;
    fi[1] = fl[1] <= am[0] ? fr[0] : fl[1] <= am[1] ? fr[1] : INF32;
    // printf("i=%d,l=%d,r=%d, am=%d,%d, fl=%d,%d, fr=%d,%d, fi=%d,%d\n", i, l, r, am[0], am[1], fl[0], fl[1], fr[0], fr[1], fi[0], fi[1]);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        f[i][0] = a[l][0];
        f[i][1] = a[l][1];
        leaf[l] = i;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i, l, r);
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        f[i][0] = a[l][0], f[i][1] = a[l][1];
    } else {
        int mid = l + r >> 1;
        if (pos <= mid) {
            segment_modify(i << 1, l, mid, pos);
        } else {
            segment_modify(i << 1 | 1, mid + 1, r, pos);
        }
        segment_update(i, l, r);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        a[i][0] = x < y ? x : y;
        a[i][1] = x < y ? y : x;
    }
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 0; i < M; i ++) {
        int x = read_int();
        int y = read_int();
        swap(a[x][0], a[y][0]);
        swap(a[x][1], a[y][1]);
        segment_modify(1, 1, N, x);
        segment_modify(1, 1, N, y);
        ans[i] = f[1][0] <= a[N][1] ? TAK : NIE;
    }
    fwrite(ans, 4, M, stdout);
    return 0;
}