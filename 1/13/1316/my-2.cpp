#define __AVX__ 1
#define __SSE__ 1
#define __SSE2__ 1
#define __SSE2_MATH__ 1
#define __SSE3__ 1
#define __SSE4_1__ 1
#define __SSE4_2__ 1
#define __SSE_MATH__ 1
#define __SSSE3__ 1

#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")

#include <immintrin.h>
#include <emmintrin.h>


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

const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 999999999;

int N, M, N2;
struct SegmentNode {
    int sum, ansl, ansr, ans;
} node[MAX_SEG], res;
inline SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.sum = a.sum + b.sum;
    c.ansl = max(a.ansl, a.sum + b.ansl);
    c.ansr = max(a.ansr + b.sum, b.ansr);
    c.ans = max(max(a.ans, b.ans), a.ansr + b.ansl);
    return c;
}

void zkwseg_modify(int i) {
    while (i >>= 1) {
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}
void zkwseg_query(int i, int j) {
    if ((i ^ j) == 1) {
        return;
    }
    if (~i & 1) {
        res = res + node[i ^ 1];
    }
    zkwseg_query(i >> 1, j >> 1);
    if (j & 1) {
        res = res + node[j ^ 1];
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (N2 = 1; N2 < N + 2; N2 <<= 1);
    for (int i = N2 + 1; i <= N2 + N; i ++) {
        int x = read_int();
        node[i] = (SegmentNode) {x, x, x, x};
    }
    for (int i = N2 - 1; i >= 1; i --) {
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
    while (M --) {
        int k = read_int();
        int x = read_int();
        int y = read_int();
        if (k == 1) {
            swap(x, x > y ? y : x);
            res = (SegmentNode) {0, -INF32, -INF32, -INF32};
            zkwseg_query(N2 + x - 1, N2 + y + 1);
            printf("%d\n", res.ans);
        } else {
            node[N2 + x] = (SegmentNode) {y, y, y, y};
            zkwseg_modify(N2 + x);
        }
    }
    return 0;
}