#define __AVX__ 1
#define __AVX2__ 1
#define __SSE__ 1
#define __SSE2__ 1
#define __SSE2_MATH__ 1
#define __SSE3__ 1
#define __SSE4_1__ 1
#define __SSE4_2__ 1
#define __SSE_MATH__ 1
#define __SSSE3__ 1
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,avx2,popcnt,tune=native")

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

typedef float f32;
const int MAX_N = 200000 + 32;

int N, M;
int p[MAX_N];
f32 x[MAX_N], y[MAX_N];
f32 bx[MAX_N], by[MAX_N];
f32 ans[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%f%f", &x[i], &y[i]);
        p[i] = i;
    }
    random_shuffle(p, p + N);
    random_shuffle(p, p + N);
    random_shuffle(p, p + N);
    M = 3e9 / N;
    M = min(M, N);
    M -= M & 7;
    for (int i = 0; i < M; i ++) {
        bx[i] = x[p[i]], by[i] = y[p[i]];
    }
    for (int i = 0; i < N; i ++) {
        register __m256 xi, yi, xd, yd, ss;
        xi = _mm256_set1_ps(x[i]);
        yi = _mm256_set1_ps(y[i]);
        ss = _mm256_set1_ps(0.f);
        register __m256 *xj = (__m256*)bx, *yj = (__m256*)by;
        for (register int j = 0; j < M; j += 8, xj ++, yj ++) {
            xd = _mm256_sub_ps(*xj, xi);
            yd = _mm256_sub_ps(*yj, yi);
            xd = _mm256_mul_ps(xd, xd);
            yd = _mm256_mul_ps(yd, yd);
            xd = _mm256_add_ps(xd, yd);
            yd = _mm256_sqrt_ps(xd);
            ss = _mm256_add_ps(ss, yd);
        }
        for (int j = 0; j < 8; j ++) {
            ans[i] += ss[j];
        }
    }
    for (int i = 0; i < N; i ++) {
        ans[i] = ans[i] * N / M;
        printf("%.4lf\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}