#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int P = 998244353;

int N = 100;
int f[MAX_N][MAX_N];
int a[MAX_N];

int main() {
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= i; j ++) {
            f[i][j] = f[i - 1][j];
            f[i][j] += f[i - 1][j + 1];
            f[i][j] -= f[i][j] >= P ? P : 0;
            if (j > 0) {
                f[i][j] += f[i - 1][j - 1];
                f[i][j] -= f[i][j] >= P ? P : 0;
            }
        }
    }
    a[0] = 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = a[i - 1];
        for (int k = 2; k <= i; k ++)  {
            a[i] = (a[i] + 1ll * a[k - 2] * a[i - k]) % P;
        }
    }
    for (int i = 0; i <= N; i ++) {
        printf("i=%d, f=%d, a=%d\n", i, f[i][0], a[i]);
    }
    return 0;    
}