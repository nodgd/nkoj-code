#pragma GCC optimize("O3")
#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const int MAX_N = 1000 + 5;

u32 N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];

inline void matrix_init(u32 x[MAX_N][MAX_N]) {
    register u32 s, c, d;
    u32 a, b;
    scanf("%u%u%u%u%u", &s, &a, &b, &c, &d);
    for (u32 i = 1; i <= N; i ++) {
        for (register u32 j = 1; j < N; j ++) {
            x[i][j] = s;
            s = s * c + d;   
        }
        x[i][N] = s;
        s = s * a + b;
    }
}

inline void matrix_multi() {
    for (u32 i = 1; i <= N; i ++) {
        for (u32 k = 1; k <= N; k ++) {
            register u32 aik = a[i][k];
            register u32* bkj = b[k] + 1;
            register u32* cij = c[i] + 1;
            register u32* ci =  c[i] + N + 1;
            while (cij != ci) {
                *cij += aik * * bkj;
                cij ++;
                bkj ++;
            }
        }
    }
}

inline u32 matrix_xor(u32 x[MAX_N][MAX_N]) {
    register u32 res = 0;
    for (u32 i = 1; i <= N; i ++) {
        for (register u32 j = 1; j <= N; j ++) {
            res ^= x[i][j];
        }
    }
    return res;
}

int main() {
    scanf("%u", &N);
    matrix_init(a);
    matrix_init(b);
    matrix_multi();
    u32 ans = matrix_xor(c);
    printf("%u\n", ans);
    return 0;
}