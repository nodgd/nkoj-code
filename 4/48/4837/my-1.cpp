#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 24 + 5;
const int MAX_M = 100 + 5;
const int MAX_2N = 1 << 24 | 5;

int N, M, N2;
int a[MAX_N], c[MAX_M];
int sa[MAX_2N];
int f[MAX_2N], g[MAX_2N], fc[MAX_2N];

int merge() {
    for (int m = 1; m < N2; m <<= 1) {
        for (register int k = 0; k < N2; k += m << 1) {
            register auto* g0 = g + k;
            register auto* g1 = g + k + m;
            register auto* g2 = g + k + m + m;
            for (; g1 != g2; *g1 ++ += *g0 ++);
        }
    }
    int res = 0;
    for (int i = 0; i < N2; i ++) {
        f[i] *= g[i];
        res += fc[i] * f[i];
    }
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    N2 = 1 << N;
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i < M; i ++) {
        scanf("%d", &c[i]);
    }
    sort(a, a + N, greater<int>());
    sort(c, c + M, greater<int>());
    for (int i = 0; i < N; i ++) {
        sa[1 << i] = a[i];
    }
    f[0] = 1, fc[0] = N & 1 ? -1 : 1;
    for (int s = 1; s < N2; s ++) {
        sa[s] = sa[s & s - 1] + sa[s & -s];
        sa[s] = sa[s] > 100000001 ? 100000001 : sa[s];
        f[s] = 1;
        fc[s] = -fc[s & s - 1];
    }
    fprintf(stderr, "start: clock=%d\n", clock());
    for (int i = 0; i < N; i ++) {
        for (int s = 0; s < N2; s ++) {
            g[s] = sa[s] <= c[i];
        }
        int res = merge();
        // printf("i=%d, res=%d\n", i, res);
        if (res) {
            printf("%d\n", i + 1);
            fprintf(stderr, "clock=%d\n", clock());
            return 0;
        }
        // printf("i=%d, f=");
        // for (int s = 0; s < N2; s ++) {
        //     printf("%d,", f[s]);
        // }
        // printf("\n");
        // break;
        fprintf(stderr, "i=%d clock=%d\n", i, clock());
    }
    printf("NIE\n");
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}