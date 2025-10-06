#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, N;
int a[MAX_N], b[MAX_N], c[MAX_N], f[MAX_N];

int main() {
    auto go = [] (int x, int y) {
        for (int t; a[x] < 0; t = c[x], x = b[y], y = t) a[x] = y;
    };
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) scanf("%d", &b[i]);
        for (int i = 1; i <= N; i ++) scanf("%d", &c[i]);
        for (int i = 1; i <= N; i ++) a[i] = f[i] = 0;
        int t = 0;
        for (int i = 1, j, k; i <= N; i ++) {
            if (a[i]) continue; 
            for (j = i, k = 1; (a[j] = -1, j = b[c[j]]) != i; k ++);
            // printf("i=%d, k=%d\n", i, k);
            if (k & 1) {
                for (j = c[i], k >>= 1; k --; j = c[b[j]]);
                go(i, j);
            } else if (f[k]) {
                go(i, f[k]), f[k] = 0, t --;
            } else {
                f[k] = c[i], t ++;
            }
        }
        if (t) {
            printf("-1\n");
        } else {
            for (int i = 1; i <= N; i ++) printf("%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    return 0;
}