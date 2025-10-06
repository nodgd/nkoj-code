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

const int MAX_N = 100000 + 16;
const int P = 998244353;
typedef long long i64;

int N, N4;
i64 x[MAX_N], y[MAX_N];
i64 ans[MAX_N];

int main() {
    __m256i v = _mm256_set1_epi64x(2333);
    for (int i = 0; i < 4; i ++) {
        printf("%lld\n", v[i]);
    }
    return 0;

    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%lld%lld", &x[i], &y[i]);
    }
    N4 = N - (N & 3);
    for (int i = 0; i < N; i ++) {
        register __m256i xi = _mm256_set1_epi64x(x[i]);
        register __m256i yi = _mm256_set1_epi64x(y[i]);
        register __m256i p = _mm256_set1_epi64x(P);
        register __m256i s = _mm256_set1_epi64x(1);
        x[i] ++;
        register __m256i *xj = (__m256i*)x;
        register __m256i *yj = (__m256i*)y;
        for (int j = 0; j < N4; j += 4) {
            register __m256i xd = _mm256_sub_epi64(xi, *xj);
            register __m256i yd = _mm256_sub_epi64(yi, *yj);
            xd = _mm256_mullo_epi64(xd, xd);
            yd = _mm256_mullo_epi64(yd, yd);
            xd = _mm256_add_epi64(xd, yd);
            // xd = _mm256_rem_epi64(xd, p);
            s = _mm256_mullo_epi64(s, xd);
            // s = _mm256_rem_epi64(s, p);
        }
        x[i] --;
        for (int j = N4; j < N; j ++) {

        }
    }
    for (int i = 1; i <= N; i ++) {

    }
    return 0;
}