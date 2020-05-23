#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, L, A, a[MAX_N];
int ey[MAX_N], enext[MAX_N], elast[MAX_N];
int f[MAX_N], F;

void dp(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp(v, u);
            F = max(F, f[u] + f[v] + 1);
            f[u] = max(f[u], f[v] + 1);
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    N = 7;
    A = 7;
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % A + 1;
    }
    for (int i = 2, k = 1; i <= N; i ++) {
        int j = max(1, i - 1 - rand() % 5);
        ey[k] = i;
        enext[k] = elast[j];
        elast[j] = k ++;
        ey[k] = j;
        enext[k] = elast[i];
        elast[i] = k ++;
    }
    dp(1, 0);
    L = (rand() << 15 | rand()) % (F + 1) & ~1;
    printf("%d %d\n", N, L);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1, j = 1; i < N; i ++, j += 2) {
        printf("%d %d\n", ey[j], ey[j + 1]);
    }
    return 0;
}