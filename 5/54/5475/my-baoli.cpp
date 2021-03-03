#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40000 + 5;

int N, K;
int a[MAX_N], c[MAX_N];
int f[2][MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1, t = 0; i <= N; i ++) {
        for (int j = a[i]; j >= 1; j -= j & -j) t -= c[j];
        f[1][i] = t += i - 1;
        for (int j = a[i]; j <= N; j += j & -j) c[j] ++;
    }
    for (int k = 2; k <= K; k ++) {
        int *f1 = f[k & 1], *f0 = f[~k & 1];
        for (int i = k; i <= N; i ++) {
            f1[i] = 1e9;
            for (int i = 1; i <= N; i ++) c[i] = 0;
            for (int l = i, t = 0; l >= k; l --) {
                for (int j = a[l]; j >= 1; j -= j & -j) t += c[j];
                f1[i] = min(f1[i], f0[l - 1] + t);
                for (int j = a[l]; j <= N; j += j & -j) c[j] ++;
            }
        }
    }
    printf("%d\n", f[K & 1][N]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}