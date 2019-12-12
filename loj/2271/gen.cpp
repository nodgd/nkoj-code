#include <bits/stdc++.h>

using namespace std;

int N, P;
int a[262144];
int f[262144];

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    for (int i = 0; i < 1e9; i += rand());
    int M = 8192;
    N = M / 2 + rand() % (M / 2);
    P = 1000000007;
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        if (rand() & 1) {
            for (int j = i; j <= N; j ++) {
                f[j] += f[j - i];
                f[j] -= f[j] >= P ? P : 0;
            }
        }
    }
    printf("%d %d\n", N, P);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", f[i]);
    }
    return 0;
}