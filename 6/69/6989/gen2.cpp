#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;
const int P = 1000000000;

int N, M, f[10], ff[10];
int a[MAX_N], b[MAX_N], bp[MAX_N];
int as[MAX_N], p[MAX_N][10];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data2.in", "w", stdout);
    N = 200000;
    M = 50000;
    for (int i = 1; i <= N; i ++) {
        a[i] = (i + 3) % 10;
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = (i + 7) % 10;
    }
    for (int i = 1, k = 0; i <= N; i ++) {
        if (i - M > 0) {
            k -= as[i - M];
        }
        if (k < 7 && (rand() << 15 | rand()) % 7000 == 0) {
            as[i] = 1;
            k ++;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int bc = ++ as[i], t;
        if (bc == 1) {
            t = (rand() << 15 | rand()) % 3000;
        } else {
            t = P / 2;
        }
        p[i][a[i]] = P - t;
        while (t) {
            int x = rand() % 10;
            int y = rand() + 1;
            y = t < 100 ? 1 : min(y, t);
            p[i][x] += y;
            t -= y;
        }
    }
    for (int x = 0; x < 10; x ++) {
        int y = rand() % (x + 1);
        f[x] = f[y];
        f[y] = x;
    }
    for (int x = 0; x < 10; x ++) {
        ff[f[x]] = x;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int x = 0; x < 10; x ++) {
            printf("%d%c", p[i][f[x]], x < 9 ? ' ' : '\n');
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d", ff[b[i]]);
    }
    printf("\n");
    return 0;
}