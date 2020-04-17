#pragma GCC optimize("O3")
#include <stdio.h>

typedef unsigned int u32;

#define MAX_N 1005

u32 N, a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];

void matrix_init(u32 x[MAX_N][MAX_N]) {
    u32 s, a, b, c, d;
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

u32 matrix_multi() {
    for (u32 i = 1; i <= N; i ++) {
        for (register u32 j = 1; j <= N; j ++) {
            c[i][j] = b[j][i];
        }
    }
    u32 ans = 0;
    for (u32 i = 1; i <= N; i ++) {
        for (u32 j = 1; j <= N; j ++) {
            register u32 v = 0;
            register u32* aik = a[i] + 1;
            register u32* cjk = c[j] + 1;
            for (register u32 k = 1; k <= N; ++ k, ++ aik, ++ cjk) {
                v += *aik * *cjk;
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