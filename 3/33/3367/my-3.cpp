#include <bits/stdc++.h>

using namespace std;

int Q, f[1 << 20], g[1 << 21];

void multi(int a[], int n, int b[], int na) {
    if (n <= 8) {
        for (int i = 0; i < n + n; i ++) {
            b[i] = 0;
        }
        for (int i = 0; i < n; i ++) {
            for (int j = 0; j < n; j ++) {
                b[i + j] += a[i] * a[j];
            }
        }
        return;
    }
    int n2 = n >> 1;
    multi(a, n2, b, na);
    multi(a + n2, n2, b + n, na);
    int *aa = f + na, *bb = g + na + na;
    for (int i = 0; i < n2; i ++) {
        aa[i] = a[i] + a[i + n2];
    }
    multi(aa, n2, bb, na + n2);
    for (int i = 0; i < n; i ++) {
        bb[i] = bb[i] - b[i] - b[n + i];
    }
    for (int i = 0; i < n - 1; i ++) {
        b[n2 + i] += bb[i];
    }
    b[n + n - 1] = 0;
}

int main() {
    const int N = 1 << 19;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j <= N; j += i) {
            f[j] ++;
        }
    }
    multi(f, N, g, N);
    for (int i = 1; i < 100; i ++) {
        printf("g[%d]=%d\n", i, g[i]);
    }
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int l, r, k = 0;
        scanf("%d%d", &l, &r);
        for (int j = l; j <= r; j ++) {
            k = g[k] < g[j] ? j : k;
        }
        printf("%d %d\n", k, g[k]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}