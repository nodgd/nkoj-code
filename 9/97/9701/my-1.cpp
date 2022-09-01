#include <cstdio>
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>
#include <ctime>

using namespace std;

typedef unsigned int u32;
typedef __m128i u128;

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

typedef u128 mt128[500][125];
typedef u32 mt32[500];

u32 T, N, M, K;
mt128 aa, bb, cc;
mt32* a = (mt32*)aa;
mt32* b = (mt32*)bb;
mt32* c = (mt32*)cc;

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int(), K = read_int();
        for (u32 i = 0; i < N; i ++) {
            for (u32 j = 0; j < M; j ++) {
                a[i][j] = read_int();
            }
        }
        for (u32 i = 0; i < M; i ++) {
            for (u32 j = 0; j < K; j ++) {
                b[i][j] = read_int();
            }
        }
        for (u32 i = 0; i < N; i ++) {
            for (u32 j = 0; j < K; j ++) {
                c[i][j] = read_int();
            }
        }
        const u32 K_ = (K - (K & 16)) >> 2;
        // const u32 K_ = 0;
        for (u32 i = 0; i < N; i ++) {
            for (int j = 0; j < M; j ++) {
                u32 k = 0;
                u32 aij = a[i][j];
                u128 aaij = _mm_set_epi32(aij, aij, aij, aij);
                u128* cci = cc[i];
                u128* bbj = bb[j];
                for (; k < K_; k += 4) {
                    cci[k + 0] = _mm_sub_epi32(cci[k + 0], _mm_mullo_epi32(aaij, bbj[k + 0]));
                    cci[k + 1] = _mm_sub_epi32(cci[k + 1], _mm_mullo_epi32(aaij, bbj[k + 1]));
                    cci[k + 2] = _mm_sub_epi32(cci[k + 2], _mm_mullo_epi32(aaij, bbj[k + 2]));
                    cci[k + 3] = _mm_sub_epi32(cci[k + 3], _mm_mullo_epi32(aaij, bbj[k + 3]));
                }
                u32* ci = c[i];
                u32* bj = b[j];
                for (k <<= 2; k < K; k ++) {
                    ci[k] -= aij * bj[k];
                }
            }
        }
        int ok = 1;
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < K; j ++) {
                ok &= c[i][j] == 0;
            }
        }
        printf(ok ? "YES\n" : "NO\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}