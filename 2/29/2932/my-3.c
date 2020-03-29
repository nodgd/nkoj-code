#pragma GCC optimize("O3")
#include <stdio.h>

typedef unsigned int u32;

#define MAX_N 1005

u32 N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];

void matrix_init(u32 x[MAX_N][MAX_N]) {
    u32 s, a, b, c, d;
    scanf("%u%u%u%u%u", &s, &a, &b, &c, &d);
    for (u32 i = 0; i < N; i ++) {
        for (register u32 j = 0; j < N - 1; j ++) {
            x[i][j] = s;
            s = s * c + d;   
        }
        x[i][N - 1] = s;
        s = s * a + b;
    }
}

u32 matrix_multi() {
    for (u32 i = 0; i < N; i ++) {
        for (register u32 j = 0; j < N; j ++) {
            c[i][j] = b[j][i];
        }
    }
    u32 ans = 0;
    u32 n = N & ~7;
    for (u32 i = 0; i < N; i ++) {
        for (u32 j = 0; j < N; j ++) {
            register u32 v = 0;
            register u32* aik = a[i];
            register u32* cjk = c[j];
            register u32 k = 0;
            while (k < n) {
                v += *aik * *cjk;
                v += *(aik + 1) * *(cjk + 1);
                v += *(aik + 2) * *(cjk + 2);
                v += *(aik + 3) * *(cjk + 3);
                v += *(aik + 4) * *(cjk + 4);
                v += *(aik + 5) * *(cjk + 5);
                v += *(aik + 6) * *(cjk + 6);
                v += *(aik + 7) * *(cjk + 7);
                k += 8;
                aik += 8;
                cjk += 8;
            }
            while (k < N) {
                v += *aik * *cjk;
                k ++;
                aik ++;
                cjk ++;
            }
            ans ^= v;
        }
    }
    return ans;
}

int main() {
    scanf("%u", &N);
    matrix_init(a);
    matrix_init(b);
    u32 ans = matrix_multi();
    printf("%u\n", ans);
    return 0;
}